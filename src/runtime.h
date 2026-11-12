#ifndef SDL3_AUDIO_RUNTIME_H
#define SDL3_AUDIO_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

/* ext-sdl3's object model: handles, the identity table, scratch, property readers. */
#include <php_sdl3_api.h>
#include "php_sdl3_audio.h"

/*
 * The probe switch. A kept refusal site reads `if (!SDL3_AUDIO_PROBE_OFF("<id>") && (<check>))`.
 * A build configured with --enable-sdl3-audio-probes lets env SDL3_AUDIO_PROBE_OFF=<id> turn
 * that one site off, so tests/Probes can show the crash the site prevents; any other build
 * compiles the switch out.
 */
#ifdef SDL3_AUDIO_PROBES
bool sdl3_audio_probe_off(const char *id);
# define SDL3_AUDIO_PROBE_OFF(id) sdl3_audio_probe_off(id)
#else
# define SDL3_AUDIO_PROBE_OFF(id) 0
#endif

extern zend_class_entry *sdl3_audio_ce_SDL_AudioSpec;
extern zend_class_entry *sdl3_audio_ce_SDL_AudioStream;

/* The stream an SDL_AudioStream parameter holds; NULL once released, which SDL rejects. */
static zend_always_inline SDL_AudioStream *sdl3_audio_stream(zval *zv)
{
	return (SDL_AudioStream *) sdl3_handle_from(Z_OBJ_P(zv))->ptr;
}

/*
 * A byte count SDL reads from a PHP string: false (and a ValueError naming `of`) when it is past
 * the string's length. Kept site sdl3-audio-length.
 */
bool sdl3_audio_length(zend_long given, size_t length, uint32_t arg, const char *of);

/* SDL_AudioSpec <-> its PHP class. Reading false means an exception is already set. */
bool sdl3_audio_spec_from(zend_object *obj, SDL_AudioSpec *out);
void sdl3_audio_spec_to(zend_object *obj, const SDL_AudioSpec *in);

/* An SDL-allocated array of count ints as a PHP list; SDL_free()s it. NULL → null. */
void sdl3_audio_int_list(zval *rv, int *items, int count);

void sdl3_audio_register_SDL_audio(int module_number);

/*
 * One SDL call that takes a stream or a device. A PHP callback runs while SDL holds that
 * stream's (and its device's) lock on SDL's audio thread, which waits for the callback, so
 * the same calls made from the callback would block on that lock. sdl3_audio_call() runs the
 * call here, or, while this thread serves a callback, hands it to the waiting audio thread,
 * which holds the locks already (SDL's mutexes are recursive) and runs it.
 */
typedef enum {
	SDL3_AUDIO_GET_DEVICE_NAME, SDL3_AUDIO_GET_DEVICE_FORMAT, SDL3_AUDIO_GET_DEVICE_CHANNEL_MAP,
	SDL3_AUDIO_OPEN_DEVICE, SDL3_AUDIO_IS_PHYSICAL, SDL3_AUDIO_IS_PLAYBACK,
	SDL3_AUDIO_PAUSE_DEVICE, SDL3_AUDIO_RESUME_DEVICE, SDL3_AUDIO_DEVICE_PAUSED,
	SDL3_AUDIO_GET_DEVICE_GAIN, SDL3_AUDIO_SET_DEVICE_GAIN, SDL3_AUDIO_CLOSE_DEVICE,
	SDL3_AUDIO_BIND_STREAMS, SDL3_AUDIO_BIND_STREAM, SDL3_AUDIO_UNBIND_STREAMS, SDL3_AUDIO_UNBIND_STREAM,
	SDL3_AUDIO_GET_STREAM_DEVICE, SDL3_AUDIO_GET_STREAM_PROPERTIES,
	SDL3_AUDIO_GET_STREAM_FORMAT, SDL3_AUDIO_SET_STREAM_FORMAT,
	SDL3_AUDIO_GET_RATIO, SDL3_AUDIO_SET_RATIO, SDL3_AUDIO_GET_STREAM_GAIN, SDL3_AUDIO_SET_STREAM_GAIN,
	SDL3_AUDIO_GET_INPUT_MAP, SDL3_AUDIO_GET_OUTPUT_MAP, SDL3_AUDIO_SET_INPUT_MAP, SDL3_AUDIO_SET_OUTPUT_MAP,
	SDL3_AUDIO_PUT, SDL3_AUDIO_PUT_NO_COPY, SDL3_AUDIO_PUT_PLANAR, SDL3_AUDIO_GET,
	SDL3_AUDIO_AVAILABLE, SDL3_AUDIO_QUEUED, SDL3_AUDIO_FLUSH, SDL3_AUDIO_CLEAR,
	SDL3_AUDIO_PAUSE_STREAM_DEVICE, SDL3_AUDIO_RESUME_STREAM_DEVICE, SDL3_AUDIO_STREAM_DEVICE_PAUSED,
	SDL3_AUDIO_LOCK, SDL3_AUDIO_UNLOCK, SDL3_AUDIO_SET_GET_CALLBACK, SDL3_AUDIO_SET_PUT_CALLBACK,
	SDL3_AUDIO_DESTROY, SDL3_AUDIO_OPEN_DEVICE_STREAM, SDL3_AUDIO_SET_POSTMIX
} sdl3_audio_op;

typedef struct {
	sdl3_audio_op op;
	SDL_AudioStream *stream;
	SDL_AudioDeviceID devid;
	const void *in;               /* data put, a channel map, a stream list, planar channels */
	void *out;                    /* bytes read */
	SDL_AudioSpec *spec;          /* in or out, by op */
	SDL_AudioSpec *spec2;
	int n, m;                     /* lengths, counts */
	int *count;                   /* out-count */
	float f;
	void *callback, *userdata;
	bool rb;
	int ri;
	float rf;
	void *rp;
	SDL_AudioDeviceID rid;
} sdl3_audio_call_t;

/* Runs c's SDL call on this thread. */
void sdl3_audio_exec(sdl3_audio_call_t *c);
/* Runs c's SDL call here, or on the audio thread whose callback this thread is serving. */
void sdl3_audio_call(sdl3_audio_call_t *c);

#endif
