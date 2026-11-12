/*
 * SDL's callbacks, served on the PHP thread that set them.
 *
 * SDL calls a stream's get/put callback and a device's postmix callback on its
 * audio thread, which never enters PHP. The trampoline posts the request,
 * raises the owner thread's EG(vm_interrupt) and waits. The owner serves it
 * from zend_interrupt_function at its next VM interrupt point. A request the
 * owner has not started within the duration of the audio it asks about is
 * withdrawn: SDL goes on with what it has (a get or put callback is not
 * required to do anything; a postmix buffer stays as SDL mixed it). Once
 * started, the audio thread waits for the closure to return, and runs the SDL
 * calls the closure makes (sdl3_audio_call): SDL holds the stream's and the
 * device's locks across the callback, and only that thread can take them.
 *
 * When SDL calls back on the owner thread itself (PHP calling
 * SDL_GetAudioStreamData or SDL_PutAudioStreamData), the closure runs inline.
 *
 * SDL calls a callback under the stream's (get/put) or device's (postmix)
 * lock and sets one under the same lock, so once a set call returns the old
 * record is never called again and can be freed.
 */

#include "callbacks.h"

#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { REQ_IDLE = 0, REQ_POSTED, REQ_STARTED };
enum { KIND_GET, KIND_PUT, KIND_POSTMIX };

typedef struct sdl3_audio_rec {
	int kind;
	SDL_AudioStream *stream;      /* get/put */
	SDL_AudioDeviceID devid;      /* postmix */
	zval fn;                      /* owner thread only */
	pthread_t owner;
	zend_atomic_bool *interrupt;
	bool dead;                    /* SDL no longer calls it, or it is being freed: requests return at once */
	bool retired;                 /* replaced while its closure ran: freed once the closure returns */
	int state;
	int additional, total;        /* get/put request */
	float *buffer;                /* postmix request */
	int buflen;
	SDL_AudioSpec spec;
	sdl3_audio_call_t *job;       /* an SDL call the closure made, for the waiting audio thread */
	bool job_done;
	struct sdl3_audio_rec *next;
} sdl3_audio_rec;

#if SDL_VERSION_ATLEAST(3, 4, 0)
typedef struct sdl3_audio_done {
	char *data;                   /* the copy SDL reads; malloc'd, freed on any thread */
	int len;
	zval fn;                      /* owner thread only; IS_UNDEF when there is none */
	pthread_t owner;
	zend_atomic_bool *interrupt;
	bool fired;                   /* SDL is done with data */
	bool orphan;                  /* its request ended first: nothing to call */
	struct sdl3_audio_done *next;
} sdl3_audio_done;

static sdl3_audio_done *dones;
#endif

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static sdl3_audio_rec *recs;
static bool stopping;             /* audio is going down: requests return at once */
static bool forked;               /* this is a forked child: SDL's threads and locks are the parent's */
static __thread sdl3_audio_rec *serving;  /* the request this thread serves now */
static void (*prev_interrupt_function)(zend_execute_data *execute_data);

static bool mine(pthread_t owner)
{
	return pthread_equal(owner, pthread_self());
}

/* ---- records ---- */

static sdl3_audio_rec *rec_new(int kind, zval *fn)
{
	sdl3_audio_rec *r = calloc(1, sizeof(*r));

	r->kind = kind;
	ZVAL_COPY(&r->fn, fn);
	r->owner = pthread_self();
	r->interrupt = &EG(vm_interrupt);

	pthread_mutex_lock(&lock);
	r->next = recs;
	recs = r;
	pthread_mutex_unlock(&lock);
	return r;
}

static void rec_unlink_locked(sdl3_audio_rec *r)
{
	for (sdl3_audio_rec **p = &recs; *p != NULL; p = &(*p)->next) {
		if (*p == r) {
			*p = r->next;
			return;
		}
	}
}

/* Owner thread: SDL no longer calls r. Freed now, or once its closure returns. */
static void rec_drop(sdl3_audio_rec *r)
{
	pthread_mutex_lock(&lock);
	r->dead = true;
	if (r->state == REQ_STARTED) {
		r->retired = true;
		pthread_mutex_unlock(&lock);
		return;
	}
	rec_unlink_locked(r);
	pthread_mutex_unlock(&lock);
	zval_ptr_dtor(&r->fn);
	free(r);
}

static sdl3_audio_rec *rec_find(int kind, SDL_AudioStream *stream, SDL_AudioDeviceID devid)
{
	sdl3_audio_rec *found = NULL;

	pthread_mutex_lock(&lock);
	for (sdl3_audio_rec *r = recs; r != NULL; r = r->next) {
		if (!r->dead && r->kind == kind && (kind == KIND_POSTMIX ? r->devid == devid : r->stream == stream)) {
			found = r;
			break;
		}
	}
	pthread_mutex_unlock(&lock);
	return found;
}

/* ---- running closures (owner thread) ---- */

static void call_closure(zval *fn, uint32_t argc, zval *argv)
{
	zval callable, retval;

	/* A closure that replaces its own callback drops the record; the call holds its own reference. */
	ZVAL_COPY(&callable, fn);
	ZVAL_UNDEF(&retval);
	call_user_function(NULL, NULL, &callable, &retval, argc, argv);
	zval_ptr_dtor(&retval);
	zval_ptr_dtor(&callable);
}

static void run_stream(sdl3_audio_rec *r, SDL_AudioStream *stream, int additional, int total)
{
	zval args[3];

	if (EG(exception)) {
		return;
	}
	sdl3_box(&args[0], stream, sdl3_audio_ce_SDL_AudioStream);
	ZVAL_LONG(&args[1], additional);
	ZVAL_LONG(&args[2], total);
	call_closure(&r->fn, 3, args);
	zval_ptr_dtor(&args[0]);
}

/* The closure gets the mixed float32 bytes by reference; a string of the same length is copied back. */
static void run_postmix(sdl3_audio_rec *r, const SDL_AudioSpec *spec, float *buffer, int buflen)
{
	zval args[3], bytes;
	size_t len = (size_t) (buflen > 0 ? buflen : 0);

	if (EG(exception)) {
		return;
	}
	object_init_ex(&args[0], sdl3_audio_ce_SDL_AudioSpec);
	sdl3_audio_spec_to(Z_OBJ(args[0]), spec);
	ZVAL_STRINGL(&bytes, (const char *) buffer, len);
	ZVAL_NEW_REF(&args[1], &bytes);
	ZVAL_LONG(&args[2], buflen);

	call_closure(&r->fn, 3, args);

	zval *out = Z_REFVAL(args[1]);
	if (!EG(exception) && Z_TYPE_P(out) == IS_STRING && Z_STRLEN_P(out) == len) {
		memcpy(buffer, Z_STRVAL_P(out), len);
	}
	zval_ptr_dtor(&args[0]);
	zval_ptr_dtor(&args[1]);
}

/* ---- SDL's side: post the request and wait ---- */

static double seconds_for(int bytes, const SDL_AudioSpec *spec)
{
	int frame = SDL_AUDIO_FRAMESIZE(*spec);
	double seconds = (frame > 0 && spec->freq > 0) ? (double) bytes / frame / spec->freq : 0.0;

	return seconds < 0.005 ? 0.005 : (seconds > 1.0 ? 1.0 : seconds);
}

/*
 * Locked, r POSTED: wake the owner, wait for it to start in time, then serve its SDL calls until it is done.
 * True when its closure retired r: the owner released the callable and r is unlinked; the caller frees r
 * once it has unlocked, since only this thread still uses it.
 */
static bool wait_for_owner(sdl3_audio_rec *r, double seconds)
{
	struct timespec deadline;
	long whole = (long) seconds;

	clock_gettime(CLOCK_REALTIME, &deadline);
	deadline.tv_sec += whole;
	deadline.tv_nsec += (long) ((seconds - (double) whole) * 1e9);
	if (deadline.tv_nsec >= 1000000000L) {
		deadline.tv_sec += 1;
		deadline.tv_nsec -= 1000000000L;
	}

	zend_atomic_bool_store(r->interrupt, true);
	while (r->state == REQ_POSTED && !stopping && !r->dead) {
		if (pthread_cond_timedwait(&cond, &lock, &deadline) == ETIMEDOUT) {
			break;
		}
	}
	if (r->state == REQ_POSTED) {
		/* Not started in time, or audio is going down: withdrawn, so the owner never serves a stale request. */
		r->state = REQ_IDLE;
		return false;
	}
	while (r->state == REQ_STARTED) {
		if (r->job != NULL && !r->job_done) {
			sdl3_audio_call_t *job = r->job;

			pthread_mutex_unlock(&lock);
			sdl3_audio_exec(job);
			pthread_mutex_lock(&lock);
			r->job_done = true;
			pthread_cond_broadcast(&cond);
			continue;
		}
		pthread_cond_wait(&cond, &lock);
	}
	if (r->retired) {
		rec_unlink_locked(r);
		return true;
	}
	return false;
}

static void SDLCALL stream_trampoline(void *userdata, SDL_AudioStream *stream, int additional_amount, int total_amount)
{
	sdl3_audio_rec *r = userdata;
	SDL_AudioSpec src = {0};

	pthread_mutex_lock(&lock);
	if (r->dead || stopping) {
		pthread_mutex_unlock(&lock);
		return;
	}
	if (mine(r->owner)) {
		pthread_mutex_unlock(&lock);
		run_stream(r, stream, additional_amount, total_amount);
		return;
	}
	pthread_mutex_unlock(&lock);

	/* The amounts are bytes of the stream's input format. SDL's lock is ours already (recursive). */
	SDL_GetAudioStreamFormat(stream, &src, NULL);

	bool retired = false;

	pthread_mutex_lock(&lock);
	if (!r->dead && !stopping) {
		r->additional = additional_amount;
		r->total = total_amount;
		r->state = REQ_POSTED;
		retired = wait_for_owner(r, seconds_for(additional_amount, &src));
	}
	pthread_mutex_unlock(&lock);
	if (retired) {
		free(r);
	}
}

static void SDLCALL postmix_trampoline(void *userdata, const SDL_AudioSpec *spec, float *buffer, int buflen)
{
	sdl3_audio_rec *r = userdata;
	SDL_AudioSpec f32 = *spec;

	pthread_mutex_lock(&lock);
	if (r->dead || stopping) {
		pthread_mutex_unlock(&lock);
		return;
	}
	if (mine(r->owner)) {
		pthread_mutex_unlock(&lock);
		run_postmix(r, spec, buffer, buflen);
		return;
	}
	r->spec = *spec;
	r->buffer = buffer;
	r->buflen = buflen;
	r->state = REQ_POSTED;
	f32.format = SDL_AUDIO_F32;
	bool retired = wait_for_owner(r, seconds_for(buflen, &f32));
	pthread_mutex_unlock(&lock);
	if (retired) {
		free(r);
	}
}

/* ---- the owner's side ---- */

#if SDL_VERSION_ATLEAST(3, 4, 0)
static void done_free(sdl3_audio_done *d)
{
	free(d->data);
	free(d);
}

static void done_unlink_locked(sdl3_audio_done *d)
{
	for (sdl3_audio_done **p = &dones; *p != NULL; p = &(*p)->next) {
		if (*p == d) {
			*p = d->next;
			return;
		}
	}
}

/* Owner thread: calls the completion closure (if call) and frees d. */
static void done_deliver(sdl3_audio_done *d, bool call)
{
	if (call && !Z_ISUNDEF(d->fn) && !EG(exception)) {
		zval args[2];

		ZVAL_STRINGL(&args[0], d->data, (size_t) d->len);
		ZVAL_LONG(&args[1], d->len);
		call_closure(&d->fn, 2, args);
		zval_ptr_dtor(&args[0]);
	}
	zval_ptr_dtor(&d->fn);
	done_free(d);
}

static void SDLCALL done_trampoline(void *userdata, const void *buf, int buflen)
{
	sdl3_audio_done *d = userdata;

	(void) buf;
	(void) buflen;
	pthread_mutex_lock(&lock);
	d->fired = true;
	if (d->orphan) {
		done_unlink_locked(d);
		pthread_mutex_unlock(&lock);
		done_free(d);
		return;
	}
	if (mine(d->owner)) {
		done_unlink_locked(d);
		pthread_mutex_unlock(&lock);
		done_deliver(d, true);
		return;
	}
	zend_atomic_bool_store(d->interrupt, true);
	pthread_mutex_unlock(&lock);
}

/* Locked: unlinks this thread's fired records into a list. */
static sdl3_audio_done *take_fired_locked(void)
{
	sdl3_audio_done *taken = NULL;

	for (sdl3_audio_done **p = &dones; *p != NULL;) {
		sdl3_audio_done *d = *p;

		if (d->fired && mine(d->owner)) {
			*p = d->next;
			d->next = taken;
			taken = d;
		} else {
			p = &d->next;
		}
	}
	return taken;
}

static void deliver_all(sdl3_audio_done *d, bool call)
{
	while (d != NULL) {
		sdl3_audio_done *next = d->next;

		done_deliver(d, call);
		d = next;
	}
}
#endif

/* Owner thread, at a VM interrupt point: serve every request posted to it. */
static void serve(void)
{
	pthread_mutex_lock(&lock);
	for (;;) {
		sdl3_audio_rec *r = NULL, *outer;

		if (EG(exception)) {
			break;
		}
		for (sdl3_audio_rec *p = recs; p != NULL; p = p->next) {
			if (p->state == REQ_POSTED && mine(p->owner)) {
				r = p;
				break;
			}
		}
		if (r == NULL) {
			break;
		}
		r->state = REQ_STARTED;
		outer = serving;
		serving = r;
		pthread_mutex_unlock(&lock);

		if (r->kind == KIND_POSTMIX) {
			run_postmix(r, &r->spec, r->buffer, r->buflen);
		} else {
			run_stream(r, r->stream, r->additional, r->total);
		}

		pthread_mutex_lock(&lock);
		serving = outer;
		if (r->retired) {
			/* The audio thread waiting on r unlinks and frees it; the callable is this thread's to release. */
			zval fn;

			ZVAL_COPY_VALUE(&fn, &r->fn);
			ZVAL_UNDEF(&r->fn);
			r->state = REQ_IDLE;
			pthread_cond_broadcast(&cond);
			pthread_mutex_unlock(&lock);
			zval_ptr_dtor(&fn);
			pthread_mutex_lock(&lock);
			continue;
		}
		r->state = REQ_IDLE;
		pthread_cond_broadcast(&cond);
	}
#if SDL_VERSION_ATLEAST(3, 4, 0)
	sdl3_audio_done *fired = take_fired_locked();
	pthread_mutex_unlock(&lock);
	deliver_all(fired, true);
#else
	pthread_mutex_unlock(&lock);
#endif
}

static void interrupt_function(zend_execute_data *execute_data)
{
	if (prev_interrupt_function) {
		prev_interrupt_function(execute_data);
	}
	serve();
}

void sdl3_audio_call(sdl3_audio_call_t *c)
{
	sdl3_audio_rec *r = serving;

	if (r == NULL) {
		sdl3_audio_exec(c);
		return;
	}
	pthread_mutex_lock(&lock);
	r->job = c;
	r->job_done = false;
	pthread_cond_broadcast(&cond);
	while (!r->job_done) {
		pthread_cond_wait(&cond, &lock);
	}
	r->job = NULL;
	pthread_mutex_unlock(&lock);
}

/* ---- setting callbacks ---- */

bool sdl3_audio_set_stream_callback(SDL_AudioStream *stream, bool get, zval *fn)
{
	int kind = get ? KIND_GET : KIND_PUT;
	sdl3_audio_rec *old = rec_find(kind, stream, 0);
	sdl3_audio_rec *r = fn != NULL ? rec_new(kind, fn) : NULL;
	sdl3_audio_call_t c = {get ? SDL3_AUDIO_SET_GET_CALLBACK : SDL3_AUDIO_SET_PUT_CALLBACK};

	if (r != NULL) {
		r->stream = stream;
	}
	c.stream = stream;
	c.callback = r != NULL ? (void *) stream_trampoline : NULL;
	c.userdata = r;
	sdl3_audio_call(&c);
	if (!c.rb) {
		if (r != NULL) {
			rec_drop(r);
		}
		return false;
	}
	if (old != NULL) {
		rec_drop(old);
	}
	return true;
}

SDL_AudioStream *sdl3_audio_open_device_stream(SDL_AudioDeviceID devid, const SDL_AudioSpec *spec, zval *fn)
{
	sdl3_audio_rec *r = fn != NULL ? rec_new(KIND_GET, fn) : NULL;
	sdl3_audio_call_t c = {SDL3_AUDIO_OPEN_DEVICE_STREAM};

	c.devid = devid;
	c.spec = (SDL_AudioSpec *) spec;
	c.callback = r != NULL ? (void *) stream_trampoline : NULL;
	c.userdata = r;
	sdl3_audio_call(&c);
	if (c.rp == NULL) {
		if (r != NULL) {
			rec_drop(r);
		}
		return NULL;
	}
	if (r != NULL) {
		sdl3_audio_call_t dev = {SDL3_AUDIO_GET_STREAM_DEVICE}, playback = {SDL3_AUDIO_IS_PLAYBACK};

		dev.stream = c.rp;
		sdl3_audio_call(&dev);
		playback.devid = dev.rid;
		sdl3_audio_call(&playback);
		/* The device starts paused: SDL calls nothing before these are set. */
		pthread_mutex_lock(&lock);
		r->stream = c.rp;
		r->kind = playback.rb ? KIND_GET : KIND_PUT;
		pthread_mutex_unlock(&lock);
	}
	return c.rp;
}

bool sdl3_audio_set_postmix_callback(SDL_AudioDeviceID devid, zval *fn)
{
	sdl3_audio_rec *old = rec_find(KIND_POSTMIX, NULL, devid);
	sdl3_audio_rec *r = fn != NULL ? rec_new(KIND_POSTMIX, fn) : NULL;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_POSTMIX};

	if (r != NULL) {
		r->devid = devid;
	}
	c.devid = devid;
	c.callback = r != NULL ? (void *) postmix_trampoline : NULL;
	c.userdata = r;
	sdl3_audio_call(&c);
	if (!c.rb) {
		if (r != NULL) {
			rec_drop(r);
		}
		return false;
	}
	if (old != NULL) {
		rec_drop(old);
	}
	return true;
}

#if SDL_VERSION_ATLEAST(3, 4, 0)
bool sdl3_audio_put_no_copy(SDL_AudioStream *stream, const char *buf, int len, zval *fn)
{
	sdl3_audio_done *d = calloc(1, sizeof(*d));
	sdl3_audio_call_t c = {SDL3_AUDIO_PUT_NO_COPY};

	d->data = malloc(len > 0 ? (size_t) len : 1);
	memcpy(d->data, buf, (size_t) (len > 0 ? len : 0));
	d->len = len;
	if (fn != NULL) {
		ZVAL_COPY(&d->fn, fn);
	} else {
		ZVAL_UNDEF(&d->fn);
	}
	d->owner = pthread_self();
	d->interrupt = &EG(vm_interrupt);
	pthread_mutex_lock(&lock);
	d->next = dones;
	dones = d;
	pthread_mutex_unlock(&lock);

	c.stream = stream;
	c.in = d->data;
	c.n = len;
	c.callback = (void *) done_trampoline;
	c.userdata = d;
	sdl3_audio_call(&c);
	if (!c.rb) {
		/* SDL calls the completion only for data it took. */
		pthread_mutex_lock(&lock);
		bool fired = d->fired;
		if (!fired) {
			done_unlink_locked(d);
		}
		pthread_mutex_unlock(&lock);
		if (!fired) {
			done_deliver(d, false);
		}
	}
	return c.rb;
}
#endif

void sdl3_audio_stream_gone(SDL_AudioStream *stream)
{
	sdl3_audio_rec *r;

	while ((r = rec_find(KIND_GET, stream, 0)) != NULL || (r = rec_find(KIND_PUT, stream, 0)) != NULL) {
		rec_drop(r);
	}
}

/* ---- lifecycle ---- */

/* This thread's live records, collected first: dropping unlinks them. */
static uint32_t own_records(sdl3_audio_rec ***out)
{
	uint32_t count = 0, i = 0;

	pthread_mutex_lock(&lock);
	for (sdl3_audio_rec *r = recs; r != NULL; r = r->next) {
		count += mine(r->owner) && !r->retired;
	}
	*out = count > 0 ? emalloc(sizeof(sdl3_audio_rec *) * count) : NULL;
	for (sdl3_audio_rec *r = recs; r != NULL && i < count; r = r->next) {
		if (mine(r->owner) && !r->retired) {
			(*out)[i++] = r;
		}
	}
	pthread_mutex_unlock(&lock);
	return count;
}

void sdl3_audio_callbacks_quit_before(void)
{
	pthread_mutex_lock(&lock);
	stopping = true;
	pthread_cond_broadcast(&cond);
	pthread_mutex_unlock(&lock);
}

void sdl3_audio_callbacks_quit_after(void)
{
	sdl3_audio_rec **own;
	uint32_t count = own_records(&own);

	/* SDL destroyed every stream and closed every device: no record is called again. */
	for (uint32_t i = 0; i < count; i++) {
		rec_drop(own[i]);
	}
	if (own != NULL) {
		efree(own);
	}
	pthread_mutex_lock(&lock);
	stopping = false;
#if SDL_VERSION_ATLEAST(3, 4, 0)
	sdl3_audio_done *fired = take_fired_locked();
	pthread_mutex_unlock(&lock);
	deliver_all(fired, true);
#else
	pthread_mutex_unlock(&lock);
#endif
}

void sdl3_audio_callbacks_rshutdown(void)
{
	sdl3_audio_rec **own;
	uint32_t count = own_records(&own);

	/* A request waiting on this thread withdraws now; SDL then takes the callback back. */
	pthread_mutex_lock(&lock);
	for (uint32_t i = 0; i < count; i++) {
		own[i]->dead = true;
	}
	pthread_cond_broadcast(&cond);
	pthread_mutex_unlock(&lock);

	for (uint32_t i = 0; i < count; i++) {
		sdl3_audio_rec *r = own[i];

		if (!forked) {
			if (r->kind == KIND_POSTMIX) {
				SDL_SetAudioPostmixCallback(r->devid, NULL, NULL);
			} else if (r->kind == KIND_GET) {
				SDL_SetAudioStreamGetCallback(r->stream, NULL, NULL);
			} else {
				SDL_SetAudioStreamPutCallback(r->stream, NULL, NULL);
			}
		}
		rec_drop(r);
	}
	if (own != NULL) {
		efree(own);
	}

#if SDL_VERSION_ATLEAST(3, 4, 0)
	/* Data SDL still holds stays until SDL is done with it; there is no closure left to call. */
	pthread_mutex_lock(&lock);
	sdl3_audio_done *fired = take_fired_locked();
	for (sdl3_audio_done *d = dones; d != NULL; d = d->next) {
		if (mine(d->owner) && !d->orphan) {
			zval_ptr_dtor(&d->fn);
			ZVAL_UNDEF(&d->fn);
			d->orphan = true;
		}
	}
	pthread_mutex_unlock(&lock);
	deliver_all(fired, false);
#endif
}

static void atfork_prepare(void)
{
	pthread_mutex_lock(&lock);
}

static void atfork_parent(void)
{
	pthread_mutex_unlock(&lock);
}

static void atfork_child(void)
{
	pthread_mutex_init(&lock, NULL);
	pthread_cond_init(&cond, NULL);
	/* SDL's audio threads stayed in the parent: nothing calls these records here. */
	for (sdl3_audio_rec *r = recs; r != NULL; r = r->next) {
		r->dead = true;
		r->state = REQ_IDLE;
	}
	forked = recs != NULL;
	stopping = false;
}

void sdl3_audio_callbacks_minit(void)
{
	prev_interrupt_function = zend_interrupt_function;
	zend_interrupt_function = interrupt_function;
	pthread_atfork(atfork_prepare, atfork_parent, atfork_child);
	sdl3_add_audio_quit_hooks(sdl3_audio_callbacks_quit_before, sdl3_audio_callbacks_quit_after);
}
