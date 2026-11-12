/*
 * SDL_audio.h: formats, devices, streams, callbacks, WAV, mixing and conversion.
 *
 * Every SDL call that takes a stream or a device goes through sdl3_audio_call(),
 * so a PHP callback can make it while SDL holds that stream's or device's lock.
 */

#include "runtime.h"
#include "callbacks.h"
#include "../stubs/SDL_audio_arginfo.h"

zend_class_entry *sdl3_audio_ce_SDL_AudioSpec;
zend_class_entry *sdl3_audio_ce_SDL_AudioStream;

SDL3_POINTER_METHODS(SDL_AudioStream)

bool sdl3_audio_length(zend_long given, size_t length, uint32_t arg, const char *of)
{
	/* SDL reads `given` bytes from the string. */
	if (!SDL3_AUDIO_PROBE_OFF("sdl3-audio-length") && (given < 0 || (zend_ulong) given > length)) {
		zend_argument_value_error(arg, "must be between 0 and the length of %s", of); /* binding:sdl3-audio-length */
		return false;
	}

	return true;
}

/* An int list (a channel map) for SDL, count elements long. NULL list → NULL. */
static int *sdl3_audio_ints_from(HashTable *list, zend_long count, sdl3_scratch *scratch)
{
	int *items;
	zval *zv;
	zend_long i = 0;

	if (list == NULL) {
		return NULL;
	}
	items = sdl3_scratch_alloc(scratch, sizeof(int) * (size_t) (count > 0 ? count : 1));
	ZEND_HASH_FOREACH_VAL(list, zv) {
		if (i == count) {
			break;
		}
		items[i++] = (int) zval_get_long(zv);
	} ZEND_HASH_FOREACH_END();

	return items;
}

bool sdl3_audio_spec_from(zend_object *obj, SDL_AudioSpec *out)
{
	zend_long format, channels, freq;

	if (!sdl3_prop_long(obj, "format", &format)
		|| !sdl3_prop_long(obj, "channels", &channels)
		|| !sdl3_prop_long(obj, "freq", &freq)) {
		return false;
	}
	out->format = (SDL_AudioFormat) format;
	out->channels = (int) channels;
	out->freq = (int) freq;
	return true;
}

void sdl3_audio_spec_to(zend_object *obj, const SDL_AudioSpec *in)
{
	zend_update_property_long(obj->ce, obj, "format", sizeof("format") - 1, (zend_long) in->format);
	zend_update_property_long(obj->ce, obj, "channels", sizeof("channels") - 1, in->channels);
	zend_update_property_long(obj->ce, obj, "freq", sizeof("freq") - 1, in->freq);
}

void sdl3_audio_int_list(zval *rv, int *items, int count)
{
	if (items == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	array_init_size(rv, (uint32_t) count);
	for (int i = 0; i < count; i++) {
		add_next_index_long(rv, items[i]);
	}
	SDL_free(items);
}

static void sdl3_audio_device_list(zval *rv, SDL_AudioDeviceID *ids, int count)
{
	if (ids == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	array_init_size(rv, (uint32_t) count);
	for (int i = 0; i < count; i++) {
		add_next_index_long(rv, (zend_long) ids[i]);
	}
	SDL_free(ids);
}

void sdl3_audio_exec(sdl3_audio_call_t *c)
{
	switch (c->op) {
	case SDL3_AUDIO_GET_DEVICE_NAME: c->rp = (void *) SDL_GetAudioDeviceName(c->devid); break;
	case SDL3_AUDIO_GET_DEVICE_FORMAT: c->rb = SDL_GetAudioDeviceFormat(c->devid, c->spec, c->count); break;
	case SDL3_AUDIO_GET_DEVICE_CHANNEL_MAP: c->rp = SDL_GetAudioDeviceChannelMap(c->devid, c->count); break;
	case SDL3_AUDIO_OPEN_DEVICE: c->rid = SDL_OpenAudioDevice(c->devid, c->spec); break;
	case SDL3_AUDIO_IS_PHYSICAL: c->rb = SDL_IsAudioDevicePhysical(c->devid); break;
	case SDL3_AUDIO_IS_PLAYBACK: c->rb = SDL_IsAudioDevicePlayback(c->devid); break;
	case SDL3_AUDIO_PAUSE_DEVICE: c->rb = SDL_PauseAudioDevice(c->devid); break;
	case SDL3_AUDIO_RESUME_DEVICE: c->rb = SDL_ResumeAudioDevice(c->devid); break;
	case SDL3_AUDIO_DEVICE_PAUSED: c->rb = SDL_AudioDevicePaused(c->devid); break;
	case SDL3_AUDIO_GET_DEVICE_GAIN: c->rf = SDL_GetAudioDeviceGain(c->devid); break;
	case SDL3_AUDIO_SET_DEVICE_GAIN: c->rb = SDL_SetAudioDeviceGain(c->devid, c->f); break;
	case SDL3_AUDIO_CLOSE_DEVICE: SDL_CloseAudioDevice(c->devid); break;
	case SDL3_AUDIO_BIND_STREAMS: c->rb = SDL_BindAudioStreams(c->devid, (SDL_AudioStream * const *) c->in, c->n); break;
	case SDL3_AUDIO_BIND_STREAM: c->rb = SDL_BindAudioStream(c->devid, c->stream); break;
	case SDL3_AUDIO_UNBIND_STREAMS: SDL_UnbindAudioStreams((SDL_AudioStream * const *) c->in, c->n); break;
	case SDL3_AUDIO_UNBIND_STREAM: SDL_UnbindAudioStream(c->stream); break;
	case SDL3_AUDIO_GET_STREAM_DEVICE: c->rid = SDL_GetAudioStreamDevice(c->stream); break;
	case SDL3_AUDIO_GET_STREAM_PROPERTIES: c->rid = (SDL_AudioDeviceID) SDL_GetAudioStreamProperties(c->stream); break;
	case SDL3_AUDIO_GET_STREAM_FORMAT: c->rb = SDL_GetAudioStreamFormat(c->stream, c->spec, c->spec2); break;
	case SDL3_AUDIO_SET_STREAM_FORMAT: c->rb = SDL_SetAudioStreamFormat(c->stream, c->spec, c->spec2); break;
	case SDL3_AUDIO_GET_RATIO: c->rf = SDL_GetAudioStreamFrequencyRatio(c->stream); break;
	case SDL3_AUDIO_SET_RATIO: c->rb = SDL_SetAudioStreamFrequencyRatio(c->stream, c->f); break;
	case SDL3_AUDIO_GET_STREAM_GAIN: c->rf = SDL_GetAudioStreamGain(c->stream); break;
	case SDL3_AUDIO_SET_STREAM_GAIN: c->rb = SDL_SetAudioStreamGain(c->stream, c->f); break;
	case SDL3_AUDIO_GET_INPUT_MAP: c->rp = SDL_GetAudioStreamInputChannelMap(c->stream, c->count); break;
	case SDL3_AUDIO_GET_OUTPUT_MAP: c->rp = SDL_GetAudioStreamOutputChannelMap(c->stream, c->count); break;
	case SDL3_AUDIO_SET_INPUT_MAP: c->rb = SDL_SetAudioStreamInputChannelMap(c->stream, (const int *) c->in, c->n); break;
	case SDL3_AUDIO_SET_OUTPUT_MAP: c->rb = SDL_SetAudioStreamOutputChannelMap(c->stream, (const int *) c->in, c->n); break;
	case SDL3_AUDIO_PUT: c->rb = SDL_PutAudioStreamData(c->stream, c->in, c->n); break;
#if SDL_VERSION_ATLEAST(3, 4, 0)
	case SDL3_AUDIO_PUT_NO_COPY: c->rb = SDL_PutAudioStreamDataNoCopy(c->stream, c->in, c->n, (SDL_AudioStreamDataCompleteCallback) c->callback, c->userdata); break;
	case SDL3_AUDIO_PUT_PLANAR: c->rb = SDL_PutAudioStreamPlanarData(c->stream, (const void * const *) c->in, c->n, c->m); break;
#else
	case SDL3_AUDIO_PUT_NO_COPY:
	case SDL3_AUDIO_PUT_PLANAR: c->rb = false; break;
#endif
	case SDL3_AUDIO_GET: c->ri = SDL_GetAudioStreamData(c->stream, c->out, c->n); break;
	case SDL3_AUDIO_AVAILABLE: c->ri = SDL_GetAudioStreamAvailable(c->stream); break;
	case SDL3_AUDIO_QUEUED: c->ri = SDL_GetAudioStreamQueued(c->stream); break;
	case SDL3_AUDIO_FLUSH: c->rb = SDL_FlushAudioStream(c->stream); break;
	case SDL3_AUDIO_CLEAR: c->rb = SDL_ClearAudioStream(c->stream); break;
	case SDL3_AUDIO_PAUSE_STREAM_DEVICE: c->rb = SDL_PauseAudioStreamDevice(c->stream); break;
	case SDL3_AUDIO_RESUME_STREAM_DEVICE: c->rb = SDL_ResumeAudioStreamDevice(c->stream); break;
	case SDL3_AUDIO_STREAM_DEVICE_PAUSED: c->rb = SDL_AudioStreamDevicePaused(c->stream); break;
	case SDL3_AUDIO_LOCK: c->rb = SDL_LockAudioStream(c->stream); break;
	case SDL3_AUDIO_UNLOCK: c->rb = SDL_UnlockAudioStream(c->stream); break;
	case SDL3_AUDIO_SET_GET_CALLBACK: c->rb = SDL_SetAudioStreamGetCallback(c->stream, (SDL_AudioStreamCallback) c->callback, c->userdata); break;
	case SDL3_AUDIO_SET_PUT_CALLBACK: c->rb = SDL_SetAudioStreamPutCallback(c->stream, (SDL_AudioStreamCallback) c->callback, c->userdata); break;
	case SDL3_AUDIO_DESTROY: SDL_DestroyAudioStream(c->stream); break;
	case SDL3_AUDIO_OPEN_DEVICE_STREAM: c->rp = SDL_OpenAudioDeviceStream(c->devid, c->spec, (SDL_AudioStreamCallback) c->callback, c->userdata); break;
	case SDL3_AUDIO_SET_POSTMIX: c->rb = SDL_SetAudioPostmixCallback(c->devid, (SDL_AudioPostmixCallback) c->callback, c->userdata); break;
	}
}

/* A call on one stream with no other argument. */
static sdl3_audio_call_t sdl3_audio_on_stream(sdl3_audio_op op, zval *stream)
{
	sdl3_audio_call_t c = {op};

	c.stream = sdl3_audio_stream(stream);
	sdl3_audio_call(&c);
	return c;
}

/* A call on one device with no other argument. */
static sdl3_audio_call_t sdl3_audio_on_device(sdl3_audio_op op, zend_long devid)
{
	sdl3_audio_call_t c = {op};

	c.devid = (SDL_AudioDeviceID) devid;
	sdl3_audio_call(&c);
	return c;
}

ZEND_METHOD(SDL_AudioSpec, __construct)
{
	zend_long format = 0, channels = 0, freq = 0;
	zend_object *self = Z_OBJ_P(ZEND_THIS);

	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(channels)
		Z_PARAM_LONG(freq)
	ZEND_PARSE_PARAMETERS_END();

	zend_update_property_long(self->ce, self, "format", sizeof("format") - 1, format);
	zend_update_property_long(self->ce, self, "channels", sizeof("channels") - 1, channels);
	zend_update_property_long(self->ce, self, "freq", sizeof("freq") - 1, freq);
}

/* The format macros: SDL's own expressions on a format value. */

ZEND_FUNCTION(SDL_DEFINE_AUDIO_FORMAT)
{
	zend_long is_signed, bigendian, flt, size;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(is_signed)
		Z_PARAM_LONG(bigendian)
		Z_PARAM_LONG(flt)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) SDL_DEFINE_AUDIO_FORMAT(is_signed, bigendian, flt, size));
}

/* The one int argument of a format macro; false when parsing threw. */
static bool sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAMETERS, SDL_AudioFormat *x)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END_EX(return false);

	*x = (SDL_AudioFormat) value;
	return true;
}

ZEND_FUNCTION(SDL_AUDIO_BITSIZE)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_BITSIZE(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_BYTESIZE)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_BYTESIZE(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISFLOAT)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISFLOAT(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISBIGENDIAN)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISBIGENDIAN(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISLITTLEENDIAN)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISLITTLEENDIAN(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISSIGNED)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISSIGNED(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISINT)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISINT(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_ISUNSIGNED)
{
	SDL_AudioFormat x;

	if (sdl3_audio_format_arg(INTERNAL_FUNCTION_PARAM_PASSTHRU, &x)) {
		RETURN_LONG((zend_long) SDL_AUDIO_ISUNSIGNED(x));
	}
}

ZEND_FUNCTION(SDL_AUDIO_FRAMESIZE)
{
	zend_object *x;
	SDL_AudioSpec spec;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(x, sdl3_audio_ce_SDL_AudioSpec)
	ZEND_PARSE_PARAMETERS_END();

	if (!sdl3_audio_spec_from(x, &spec)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) SDL_AUDIO_FRAMESIZE(spec));
}

/* Backends and devices. */

ZEND_FUNCTION(SDL_GetNumAudioDrivers)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG(SDL_GetNumAudioDrivers());
}

ZEND_FUNCTION(SDL_GetAudioDriver)
{
	zend_long index;
	const char *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	name = SDL_GetAudioDriver((int) index);
	if (name == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(name);
}

ZEND_FUNCTION(SDL_GetCurrentAudioDriver)
{
	const char *name;

	ZEND_PARSE_PARAMETERS_NONE();
	name = SDL_GetCurrentAudioDriver();
	if (name == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(name);
}

ZEND_FUNCTION(SDL_GetAudioPlaybackDevices)
{
	zval *count_ref;
	int count = 0;
	SDL_AudioDeviceID *ids;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(count_ref)
	ZEND_PARSE_PARAMETERS_END();

	ids = SDL_GetAudioPlaybackDevices(&count);
	ZEND_TRY_ASSIGN_REF_LONG(count_ref, count);
	sdl3_audio_device_list(return_value, ids, count);
}

ZEND_FUNCTION(SDL_GetAudioRecordingDevices)
{
	zval *count_ref;
	int count = 0;
	SDL_AudioDeviceID *ids;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(count_ref)
	ZEND_PARSE_PARAMETERS_END();

	ids = SDL_GetAudioRecordingDevices(&count);
	ZEND_TRY_ASSIGN_REF_LONG(count_ref, count);
	sdl3_audio_device_list(return_value, ids, count);
}

ZEND_FUNCTION(SDL_GetAudioDeviceName)
{
	zend_long devid;
	sdl3_audio_call_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	c = sdl3_audio_on_device(SDL3_AUDIO_GET_DEVICE_NAME, devid);
	if (c.rp == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING((const char *) c.rp);
}

ZEND_FUNCTION(SDL_GetAudioDeviceFormat)
{
	zend_long devid;
	zend_object *spec_obj;
	zval *frames_ref;
	SDL_AudioSpec spec = {0};
	int frames = 0;
	sdl3_audio_call_t c = {SDL3_AUDIO_GET_DEVICE_FORMAT};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(devid)
		Z_PARAM_OBJ_OF_CLASS(spec_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_ZVAL(frames_ref)
	ZEND_PARSE_PARAMETERS_END();

	c.devid = (SDL_AudioDeviceID) devid;
	c.spec = &spec;
	c.count = &frames;
	sdl3_audio_call(&c);
	if (c.rb) {
		sdl3_audio_spec_to(spec_obj, &spec);
	}
	ZEND_TRY_ASSIGN_REF_LONG(frames_ref, frames);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_GetAudioDeviceChannelMap)
{
	zend_long devid;
	zval *count_ref;
	int count = 0;
	sdl3_audio_call_t c = {SDL3_AUDIO_GET_DEVICE_CHANNEL_MAP};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(devid)
		Z_PARAM_ZVAL(count_ref)
	ZEND_PARSE_PARAMETERS_END();

	c.devid = (SDL_AudioDeviceID) devid;
	c.count = &count;
	sdl3_audio_call(&c);
	ZEND_TRY_ASSIGN_REF_LONG(count_ref, count);
	sdl3_audio_int_list(return_value, c.rp, count);
}

ZEND_FUNCTION(SDL_IsAudioDevicePhysical)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_device(SDL3_AUDIO_IS_PHYSICAL, devid).rb);
}

ZEND_FUNCTION(SDL_IsAudioDevicePlayback)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_device(SDL3_AUDIO_IS_PLAYBACK, devid).rb);
}

ZEND_FUNCTION(SDL_GetAudioFormatName)
{
	zend_long format;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(format)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_STRING(SDL_GetAudioFormatName((SDL_AudioFormat) format));
}

ZEND_FUNCTION(SDL_GetSilenceValueForFormat)
{
	zend_long format;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(format)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(SDL_GetSilenceValueForFormat((SDL_AudioFormat) format));
}

/* Streams. */

ZEND_FUNCTION(SDL_CreateAudioStream)
{
	zend_object *src_obj = NULL, *dst_obj = NULL;
	SDL_AudioSpec src, dst;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(src_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(dst_obj, sdl3_audio_ce_SDL_AudioSpec)
	ZEND_PARSE_PARAMETERS_END();

	if ((src_obj != NULL && !sdl3_audio_spec_from(src_obj, &src))
		|| (dst_obj != NULL && !sdl3_audio_spec_from(dst_obj, &dst))) {
		RETURN_THROWS();
	}
	sdl3_box(return_value, SDL_CreateAudioStream(src_obj != NULL ? &src : NULL, dst_obj != NULL ? &dst : NULL),
		sdl3_audio_ce_SDL_AudioStream);
}

ZEND_FUNCTION(SDL_GetAudioStreamProperties)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) sdl3_audio_on_stream(SDL3_AUDIO_GET_STREAM_PROPERTIES, stream).rid);
}

ZEND_FUNCTION(SDL_GetAudioStreamFormat)
{
	zval *stream;
	zend_object *src_obj = NULL, *dst_obj = NULL;
	SDL_AudioSpec src = {0}, dst = {0};
	sdl3_audio_call_t c = {SDL3_AUDIO_GET_STREAM_FORMAT};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(src_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(dst_obj, sdl3_audio_ce_SDL_AudioSpec)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.spec = src_obj != NULL ? &src : NULL;
	c.spec2 = dst_obj != NULL ? &dst : NULL;
	sdl3_audio_call(&c);
	if (c.rb && src_obj != NULL) {
		sdl3_audio_spec_to(src_obj, &src);
	}
	if (c.rb && dst_obj != NULL) {
		sdl3_audio_spec_to(dst_obj, &dst);
	}
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_SetAudioStreamFormat)
{
	zval *stream;
	zend_object *src_obj = NULL, *dst_obj = NULL;
	SDL_AudioSpec src, dst;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_STREAM_FORMAT};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(src_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(dst_obj, sdl3_audio_ce_SDL_AudioSpec)
	ZEND_PARSE_PARAMETERS_END();

	if ((src_obj != NULL && !sdl3_audio_spec_from(src_obj, &src))
		|| (dst_obj != NULL && !sdl3_audio_spec_from(dst_obj, &dst))) {
		RETURN_THROWS();
	}
	c.stream = sdl3_audio_stream(stream);
	c.spec = src_obj != NULL ? &src : NULL;
	c.spec2 = dst_obj != NULL ? &dst : NULL;
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_GetAudioStreamFrequencyRatio)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_DOUBLE((double) sdl3_audio_on_stream(SDL3_AUDIO_GET_RATIO, stream).rf);
}

ZEND_FUNCTION(SDL_SetAudioStreamFrequencyRatio)
{
	zval *stream;
	double ratio;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_RATIO};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_DOUBLE(ratio)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.f = (float) ratio;
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_GetAudioStreamGain)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_DOUBLE((double) sdl3_audio_on_stream(SDL3_AUDIO_GET_STREAM_GAIN, stream).rf);
}

ZEND_FUNCTION(SDL_SetAudioStreamGain)
{
	zval *stream;
	double gain;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_STREAM_GAIN};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_DOUBLE(gain)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.f = (float) gain;
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_GetAudioStreamInputChannelMap)
{
	zval *stream, *count_ref;
	int count = 0;
	sdl3_audio_call_t c = {SDL3_AUDIO_GET_INPUT_MAP};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ZVAL(count_ref)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.count = &count;
	sdl3_audio_call(&c);
	ZEND_TRY_ASSIGN_REF_LONG(count_ref, count);
	sdl3_audio_int_list(return_value, c.rp, count);
}

ZEND_FUNCTION(SDL_GetAudioStreamOutputChannelMap)
{
	zval *stream, *count_ref;
	int count = 0;
	sdl3_audio_call_t c = {SDL3_AUDIO_GET_OUTPUT_MAP};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ZVAL(count_ref)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.count = &count;
	sdl3_audio_call(&c);
	ZEND_TRY_ASSIGN_REF_LONG(count_ref, count);
	sdl3_audio_int_list(return_value, c.rp, count);
}

ZEND_FUNCTION(SDL_SetAudioStreamInputChannelMap)
{
	zval *stream;
	HashTable *chmap = NULL;
	zend_long count;
	sdl3_scratch scratch;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_INPUT_MAP};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ARRAY_HT_OR_NULL(chmap)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (chmap != NULL && !sdl3_list_count(count, zend_hash_num_elements(chmap), 3, 2)) {
		RETURN_THROWS();
	}
	sdl3_scratch_init(&scratch);
	c.stream = sdl3_audio_stream(stream);
	c.in = sdl3_audio_ints_from(chmap, count, &scratch);
	c.n = (int) count;
	sdl3_audio_call(&c);
	sdl3_scratch_free(&scratch);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_SetAudioStreamOutputChannelMap)
{
	zval *stream;
	HashTable *chmap = NULL;
	zend_long count;
	sdl3_scratch scratch;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_OUTPUT_MAP};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ARRAY_HT_OR_NULL(chmap)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (chmap != NULL && !sdl3_list_count(count, zend_hash_num_elements(chmap), 3, 2)) {
		RETURN_THROWS();
	}
	sdl3_scratch_init(&scratch);
	c.stream = sdl3_audio_stream(stream);
	c.in = sdl3_audio_ints_from(chmap, count, &scratch);
	c.n = (int) count;
	sdl3_audio_call(&c);
	sdl3_scratch_free(&scratch);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_PutAudioStreamData)
{
	zval *stream;
	zend_string *buf;
	zend_long len;
	sdl3_audio_call_t c = {SDL3_AUDIO_PUT};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_STR(buf)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!sdl3_audio_length(len, ZSTR_LEN(buf), 3, "argument #2 ($buf)")) {
		RETURN_THROWS();
	}
	c.stream = sdl3_audio_stream(stream);
	c.in = ZSTR_VAL(buf);
	c.n = (int) len;
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

#if SDL_VERSION_ATLEAST(3, 4, 0)
ZEND_FUNCTION(SDL_PutAudioStreamDataNoCopy)
{
	zval *stream;
	zend_string *buf;
	zend_long len;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_STR(buf)
		Z_PARAM_LONG(len)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	if (!sdl3_audio_length(len, ZSTR_LEN(buf), 3, "argument #2 ($buf)")) {
		RETURN_THROWS();
	}
	RETURN_BOOL(sdl3_audio_put_no_copy(sdl3_audio_stream(stream), ZSTR_VAL(buf), (int) len,
		ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL));
}

ZEND_FUNCTION(SDL_PutAudioStreamPlanarData)
{
	zval *stream, *zv;
	HashTable *channel_buffers = NULL;
	zend_long num_channels, num_samples;
	SDL_AudioSpec src = {0};
	const void **buffers = NULL;
	zend_string **held = NULL;
	size_t need, slots;
	uint32_t i = 0;
	sdl3_audio_call_t c = {SDL3_AUDIO_PUT_PLANAR}, format = {SDL3_AUDIO_GET_STREAM_FORMAT};

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ARRAY_HT_OR_NULL(channel_buffers)
		Z_PARAM_LONG(num_channels)
		Z_PARAM_LONG(num_samples)
	ZEND_PARSE_PARAMETERS_END();

	c.stream = sdl3_audio_stream(stream);
	c.n = (int) num_channels;
	c.m = (int) num_samples;
	if (channel_buffers == NULL) {
		sdl3_audio_call(&c);
		RETURN_BOOL(c.rb);
	}
	if (!sdl3_list_count(num_channels, zend_hash_num_elements(channel_buffers), 3, 2)) {
		RETURN_THROWS();
	}

	/* SDL reads num_samples samples of the stream's input format from every channel string. */
	format.stream = c.stream;
	format.spec = &src;
	sdl3_audio_call(&format);
	need = (size_t) (num_samples > 0 ? num_samples : 0) * SDL_AUDIO_BYTESIZE(src.format);

	slots = (size_t) (num_channels > 0 ? num_channels : 1);
	buffers = ecalloc(slots, sizeof(void *));
	held = ecalloc(slots, sizeof(zend_string *));
	ZEND_HASH_FOREACH_VAL(channel_buffers, zv) {
		if (i == (uint32_t) num_channels) {
			break;
		}
		if (Z_TYPE_P(zv) != IS_NULL) {
			held[i] = zval_try_get_string(zv);
			if (held[i] == NULL) {
				goto done;
			}
			if (!sdl3_audio_length((zend_long) need, ZSTR_LEN(held[i]), 4, "every string in argument #2 ($channel_buffers), in bytes of the stream's input format")) {
				goto done;
			}
			buffers[i] = ZSTR_VAL(held[i]);
		}
		i++;
	} ZEND_HASH_FOREACH_END();

	c.in = buffers;
	sdl3_audio_call(&c);
	RETVAL_BOOL(c.rb);

done:
	for (size_t j = 0; j < slots; j++) {
		if (held[j] != NULL) {
			zend_string_release(held[j]);
		}
	}
	efree(held);
	efree(buffers);
}
#endif

ZEND_FUNCTION(SDL_GetAudioStreamData)
{
	zval *stream, *buf_ref;
	zend_long len;
	zend_string *buf;
	sdl3_audio_call_t c = {SDL3_AUDIO_GET};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_ZVAL(buf_ref)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	buf = zend_string_alloc((size_t) (len > 0 ? len : 0), 0);
	c.stream = sdl3_audio_stream(stream);
	c.out = ZSTR_VAL(buf);
	c.n = (int) len;
	sdl3_audio_call(&c);
	if (c.ri < 0) {
		zend_string_efree(buf);
		ZEND_TRY_ASSIGN_REF_NULL(buf_ref);
		RETURN_LONG(c.ri);
	}
	buf = zend_string_truncate(buf, (size_t) c.ri, 0);
	ZSTR_VAL(buf)[c.ri] = '\0';
	ZEND_TRY_ASSIGN_REF_STR(buf_ref, buf);
	RETURN_LONG(c.ri);
}

ZEND_FUNCTION(SDL_GetAudioStreamAvailable)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(sdl3_audio_on_stream(SDL3_AUDIO_AVAILABLE, stream).ri);
}

ZEND_FUNCTION(SDL_GetAudioStreamQueued)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(sdl3_audio_on_stream(SDL3_AUDIO_QUEUED, stream).ri);
}

ZEND_FUNCTION(SDL_FlushAudioStream)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_FLUSH, stream).rb);
}

ZEND_FUNCTION(SDL_ClearAudioStream)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_CLEAR, stream).rb);
}

ZEND_FUNCTION(SDL_LockAudioStream)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_LOCK, stream).rb);
}

ZEND_FUNCTION(SDL_UnlockAudioStream)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_UNLOCK, stream).rb);
}

ZEND_FUNCTION(SDL_SetAudioStreamGetCallback)
{
	zval *stream;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_set_stream_callback(sdl3_audio_stream(stream), true,
		ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL));
}

ZEND_FUNCTION(SDL_SetAudioStreamPutCallback)
{
	zval *stream;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_set_stream_callback(sdl3_audio_stream(stream), false,
		ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL));
}

ZEND_FUNCTION(SDL_DestroyAudioStream)
{
	zval *stream;
	SDL_AudioStream *native;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	native = sdl3_audio_stream(stream);
	sdl3_audio_on_stream(SDL3_AUDIO_DESTROY, stream);
	sdl3_release(Z_OBJ_P(stream));
	if (native != NULL) {
		sdl3_audio_stream_gone(native);
	}
}

/* Devices. */

ZEND_FUNCTION(SDL_OpenAudioDevice)
{
	zend_long devid;
	zend_object *spec_obj = NULL;
	SDL_AudioSpec spec;
	sdl3_audio_call_t c = {SDL3_AUDIO_OPEN_DEVICE};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(devid)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(spec_obj, sdl3_audio_ce_SDL_AudioSpec)
	ZEND_PARSE_PARAMETERS_END();

	if (spec_obj != NULL && !sdl3_audio_spec_from(spec_obj, &spec)) {
		RETURN_THROWS();
	}
	c.devid = (SDL_AudioDeviceID) devid;
	c.spec = spec_obj != NULL ? &spec : NULL;
	sdl3_audio_call(&c);
	RETURN_LONG((zend_long) c.rid);
}

ZEND_FUNCTION(SDL_PauseAudioDevice)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_device(SDL3_AUDIO_PAUSE_DEVICE, devid).rb);
}

ZEND_FUNCTION(SDL_ResumeAudioDevice)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_device(SDL3_AUDIO_RESUME_DEVICE, devid).rb);
}

ZEND_FUNCTION(SDL_AudioDevicePaused)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_device(SDL3_AUDIO_DEVICE_PAUSED, devid).rb);
}

ZEND_FUNCTION(SDL_GetAudioDeviceGain)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_DOUBLE((double) sdl3_audio_on_device(SDL3_AUDIO_GET_DEVICE_GAIN, devid).rf);
}

ZEND_FUNCTION(SDL_SetAudioDeviceGain)
{
	zend_long devid;
	double gain;
	sdl3_audio_call_t c = {SDL3_AUDIO_SET_DEVICE_GAIN};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(devid)
		Z_PARAM_DOUBLE(gain)
	ZEND_PARSE_PARAMETERS_END();

	c.devid = (SDL_AudioDeviceID) devid;
	c.f = (float) gain;
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_CloseAudioDevice)
{
	zend_long devid;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(devid)
	ZEND_PARSE_PARAMETERS_END();

	sdl3_audio_on_device(SDL3_AUDIO_CLOSE_DEVICE, devid);
}

/* A list of SDL_AudioStream handles as SDL's array, count elements long; false when an element threw. */
static bool sdl3_audio_streams_from(HashTable *list, zend_long count, SDL_AudioStream ***out, sdl3_scratch *scratch)
{
	zval *zv;
	zend_long i = 0;

	*out = NULL;
	if (list == NULL) {
		return true;
	}
	*out = sdl3_scratch_alloc(scratch, sizeof(SDL_AudioStream *) * (size_t) (count > 0 ? count : 1));
	ZEND_HASH_FOREACH_VAL(list, zv) {
		if (i == count) {
			break;
		}
		(*out)[i++] = sdl3_handle_ptr(zv, sdl3_audio_ce_SDL_AudioStream, 0);
		if (EG(exception)) {
			return false;
		}
	} ZEND_HASH_FOREACH_END();

	return true;
}

ZEND_FUNCTION(SDL_BindAudioStreams)
{
	zend_long devid, num_streams;
	HashTable *streams = NULL;
	SDL_AudioStream **list;
	sdl3_scratch scratch;
	sdl3_audio_call_t c = {SDL3_AUDIO_BIND_STREAMS};

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(devid)
		Z_PARAM_ARRAY_HT_OR_NULL(streams)
		Z_PARAM_LONG(num_streams)
	ZEND_PARSE_PARAMETERS_END();

	if (streams != NULL && !sdl3_list_count(num_streams, zend_hash_num_elements(streams), 3, 2)) {
		RETURN_THROWS();
	}
	sdl3_scratch_init(&scratch);
	if (!sdl3_audio_streams_from(streams, num_streams, &list, &scratch)) {
		sdl3_scratch_free(&scratch);
		RETURN_THROWS();
	}
	c.devid = (SDL_AudioDeviceID) devid;
	c.in = list;
	c.n = (int) num_streams;
	sdl3_audio_call(&c);
	sdl3_scratch_free(&scratch);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_BindAudioStream)
{
	zend_long devid;
	zval *stream;
	sdl3_audio_call_t c = {SDL3_AUDIO_BIND_STREAM};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(devid)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	c.devid = (SDL_AudioDeviceID) devid;
	c.stream = sdl3_audio_stream(stream);
	sdl3_audio_call(&c);
	RETURN_BOOL(c.rb);
}

ZEND_FUNCTION(SDL_UnbindAudioStreams)
{
	zend_long num_streams;
	HashTable *streams = NULL;
	SDL_AudioStream **list;
	sdl3_scratch scratch;
	sdl3_audio_call_t c = {SDL3_AUDIO_UNBIND_STREAMS};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY_HT_OR_NULL(streams)
		Z_PARAM_LONG(num_streams)
	ZEND_PARSE_PARAMETERS_END();

	if (streams != NULL && !sdl3_list_count(num_streams, zend_hash_num_elements(streams), 2, 1)) {
		RETURN_THROWS();
	}
	sdl3_scratch_init(&scratch);
	if (sdl3_audio_streams_from(streams, num_streams, &list, &scratch)) {
		c.in = list;
		c.n = (int) num_streams;
		sdl3_audio_call(&c);
	}
	sdl3_scratch_free(&scratch);
}

ZEND_FUNCTION(SDL_UnbindAudioStream)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	sdl3_audio_on_stream(SDL3_AUDIO_UNBIND_STREAM, stream);
}

ZEND_FUNCTION(SDL_GetAudioStreamDevice)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) sdl3_audio_on_stream(SDL3_AUDIO_GET_STREAM_DEVICE, stream).rid);
}

ZEND_FUNCTION(SDL_PauseAudioStreamDevice)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_PAUSE_STREAM_DEVICE, stream).rb);
}

ZEND_FUNCTION(SDL_ResumeAudioStreamDevice)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_RESUME_STREAM_DEVICE, stream).rb);
}

ZEND_FUNCTION(SDL_AudioStreamDevicePaused)
{
	zval *stream;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(stream, sdl3_audio_ce_SDL_AudioStream)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_on_stream(SDL3_AUDIO_STREAM_DEVICE_PAUSED, stream).rb);
}

ZEND_FUNCTION(SDL_OpenAudioDeviceStream)
{
	zend_long devid;
	zend_object *spec_obj = NULL;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	SDL_AudioSpec spec;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(devid)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(spec_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	if (spec_obj != NULL && !sdl3_audio_spec_from(spec_obj, &spec)) {
		RETURN_THROWS();
	}
	sdl3_box(return_value, sdl3_audio_open_device_stream((SDL_AudioDeviceID) devid, spec_obj != NULL ? &spec : NULL,
		ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL), sdl3_audio_ce_SDL_AudioStream);
}

ZEND_FUNCTION(SDL_SetAudioPostmixCallback)
{
	zend_long devid;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(devid)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(sdl3_audio_set_postmix_callback((SDL_AudioDeviceID) devid,
		ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL));
}

/* WAV, mixing, conversion. SDL's allocated outputs are copied into PHP strings, then SDL_free()d. */

static void sdl3_audio_assign_buffer(zval *buf_ref, zval *len_ref, bool ok, Uint8 *buf, zend_long len)
{
	if (ok && buf != NULL) {
		ZEND_TRY_ASSIGN_REF_STRINGL(buf_ref, (const char *) buf, (size_t) len);
		ZEND_TRY_ASSIGN_REF_LONG(len_ref, len);
	} else {
		ZEND_TRY_ASSIGN_REF_NULL(buf_ref);
		ZEND_TRY_ASSIGN_REF_LONG(len_ref, 0);
	}
	SDL_free(buf);
}

ZEND_FUNCTION(SDL_LoadWAV_IO)
{
	zval *src, *buf_ref, *len_ref;
	bool closeio;
	zend_object *spec_obj;
	SDL_AudioSpec spec = {0};
	Uint8 *buf = NULL;
	Uint32 len = 0;
	bool ok;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(src, sdl3_ce_SDL_IOStream)
		Z_PARAM_BOOL(closeio)
		Z_PARAM_OBJ_OF_CLASS(spec_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_ZVAL(buf_ref)
		Z_PARAM_ZVAL(len_ref)
	ZEND_PARSE_PARAMETERS_END();

	ok = SDL_LoadWAV_IO((SDL_IOStream *) sdl3_handle_from(Z_OBJ_P(src))->ptr, closeio, &spec, &buf, &len);
	if (closeio) {
		sdl3_release(Z_OBJ_P(src));
	}
	if (ok) {
		sdl3_audio_spec_to(spec_obj, &spec);
	}
	sdl3_audio_assign_buffer(buf_ref, len_ref, ok, buf, (zend_long) len);
	RETURN_BOOL(ok);
}

ZEND_FUNCTION(SDL_LoadWAV)
{
	zend_string *path;
	zval *buf_ref, *len_ref;
	zend_object *spec_obj;
	SDL_AudioSpec spec = {0};
	Uint8 *buf = NULL;
	Uint32 len = 0;
	bool ok;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_PATH_STR(path)
		Z_PARAM_OBJ_OF_CLASS(spec_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_ZVAL(buf_ref)
		Z_PARAM_ZVAL(len_ref)
	ZEND_PARSE_PARAMETERS_END();

	ok = SDL_LoadWAV(ZSTR_VAL(path), &spec, &buf, &len);
	if (ok) {
		sdl3_audio_spec_to(spec_obj, &spec);
	}
	sdl3_audio_assign_buffer(buf_ref, len_ref, ok, buf, (zend_long) len);
	RETURN_BOOL(ok);
}

ZEND_FUNCTION(SDL_MixAudio)
{
	zval *dst_ref;
	zend_string *src, *dst_in, *dst;
	zend_long format, len;
	double volume;
	bool ok;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_ZVAL(dst_ref)
		Z_PARAM_STR(src)
		Z_PARAM_LONG(format)
		Z_PARAM_LONG(len)
		Z_PARAM_DOUBLE(volume)
	ZEND_PARSE_PARAMETERS_END();

	dst_in = zval_try_get_string(Z_REFVAL_P(dst_ref));
	if (dst_in == NULL) {
		RETURN_THROWS();
	}
	if (!sdl3_audio_length(len, MIN(ZSTR_LEN(dst_in), ZSTR_LEN(src)), 4, "arguments #1 ($dst) and #2 ($src)")) {
		zend_string_release(dst_in);
		RETURN_THROWS();
	}
	dst = zend_string_init(ZSTR_VAL(dst_in), ZSTR_LEN(dst_in), 0);
	zend_string_release(dst_in);
	ok = SDL_MixAudio((Uint8 *) ZSTR_VAL(dst), (const Uint8 *) ZSTR_VAL(src), (SDL_AudioFormat) format, (Uint32) len, (float) volume);
	ZEND_TRY_ASSIGN_REF_STR(dst_ref, dst);
	RETURN_BOOL(ok);
}

ZEND_FUNCTION(SDL_ConvertAudioSamples)
{
	zend_object *src_obj, *dst_obj;
	zend_string *src_data;
	zend_long src_len;
	zval *dst_ref, *len_ref;
	SDL_AudioSpec src, dst;
	Uint8 *out = NULL;
	int out_len = 0;
	bool ok;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJ_OF_CLASS(src_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_STR(src_data)
		Z_PARAM_LONG(src_len)
		Z_PARAM_OBJ_OF_CLASS(dst_obj, sdl3_audio_ce_SDL_AudioSpec)
		Z_PARAM_ZVAL(dst_ref)
		Z_PARAM_ZVAL(len_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!sdl3_audio_spec_from(src_obj, &src) || !sdl3_audio_spec_from(dst_obj, &dst)) {
		RETURN_THROWS();
	}
	if (!sdl3_audio_length(src_len, ZSTR_LEN(src_data), 3, "argument #2 ($src_data)")) {
		RETURN_THROWS();
	}
	ok = SDL_ConvertAudioSamples(&src, (const Uint8 *) ZSTR_VAL(src_data), (int) src_len, &dst, &out, &out_len);
	sdl3_audio_assign_buffer(dst_ref, len_ref, ok, out, (zend_long) out_len);
	RETURN_BOOL(ok);
}

/* SDL destroyed every stream when audio went down. */
static void sdl3_audio_streams_gone(void)
{
	sdl3_release_all(sdl3_audio_ce_SDL_AudioStream);
}

void sdl3_audio_register_SDL_audio(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_SDL_audio_symbols(module_number);

	sdl3_audio_ce_SDL_AudioSpec = register_class_SDL_AudioSpec();
	sdl3_struct_setup(sdl3_audio_ce_SDL_AudioSpec);
	sdl3_audio_ce_SDL_AudioStream = register_class_SDL_AudioStream();
	sdl3_handle_setup(sdl3_audio_ce_SDL_AudioStream);

	sdl3_add_audio_quit_hooks(NULL, sdl3_audio_streams_gone);
}
