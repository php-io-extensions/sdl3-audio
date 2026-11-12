/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: b5d31cd541e924a8d23474ba9a7ebe9c0335f609 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_DEFINE_AUDIO_FORMAT, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, signed, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bigendian, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flt, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_AUDIO_BITSIZE, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_AUDIO_BYTESIZE arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISFLOAT arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISBIGENDIAN arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISLITTLEENDIAN arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISSIGNED arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISINT arginfo_SDL_AUDIO_BITSIZE

#define arginfo_SDL_AUDIO_ISUNSIGNED arginfo_SDL_AUDIO_BITSIZE

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_AUDIO_FRAMESIZE, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, x, SDL_AudioSpec, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetNumAudioDrivers, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioDriver, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetCurrentAudioDriver, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioPlaybackDevices, 0, 1, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_SDL_GetAudioRecordingDevices arginfo_SDL_GetAudioPlaybackDevices

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioDeviceName, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioDeviceFormat, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, spec, SDL_AudioSpec, 0)
	ZEND_ARG_TYPE_INFO(1, sample_frames, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioDeviceChannelMap, 0, 2, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SDL_CreateAudioStream, 0, 2, SDL_AudioStream, 1)
	ZEND_ARG_OBJ_INFO(0, src_spec, SDL_AudioSpec, 1)
	ZEND_ARG_OBJ_INFO(0, dst_spec, SDL_AudioSpec, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioStreamProperties, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioStreamFormat, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_OBJ_INFO(0, src_spec, SDL_AudioSpec, 1)
	ZEND_ARG_OBJ_INFO(0, dst_spec, SDL_AudioSpec, 1)
ZEND_END_ARG_INFO()

#define arginfo_SDL_SetAudioStreamFormat arginfo_SDL_GetAudioStreamFormat

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioStreamFrequencyRatio, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioStreamFrequencyRatio, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, ratio, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_GetAudioStreamGain arginfo_SDL_GetAudioStreamFrequencyRatio

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioStreamGain, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, gain, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioStreamInputChannelMap, 0, 2, IS_ARRAY, 1)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_SDL_GetAudioStreamOutputChannelMap arginfo_SDL_GetAudioStreamInputChannelMap

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioStreamInputChannelMap, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, chmap, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_SetAudioStreamOutputChannelMap arginfo_SDL_SetAudioStreamInputChannelMap

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_PutAudioStreamData, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

#if SDL_VERSION_ATLEAST(3, 4, 0)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_PutAudioStreamDataNoCopy, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_PutAudioStreamPlanarData, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, channel_buffers, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_channels, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, num_samples, IS_LONG, 0)
ZEND_END_ARG_INFO()
#endif

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioStreamData, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(1, buf, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_GetAudioStreamAvailable arginfo_SDL_GetAudioStreamProperties

#define arginfo_SDL_GetAudioStreamQueued arginfo_SDL_GetAudioStreamProperties

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_FlushAudioStream, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_ClearAudioStream arginfo_SDL_FlushAudioStream

#define arginfo_SDL_LockAudioStream arginfo_SDL_FlushAudioStream

#define arginfo_SDL_UnlockAudioStream arginfo_SDL_FlushAudioStream

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioStreamGetCallback, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_SDL_SetAudioStreamPutCallback arginfo_SDL_SetAudioStreamGetCallback

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_DestroyAudioStream, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_OpenAudioDevice, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, spec, SDL_AudioSpec, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_PauseAudioDevice, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_ResumeAudioDevice arginfo_SDL_PauseAudioDevice

#define arginfo_SDL_AudioDevicePaused arginfo_SDL_PauseAudioDevice

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioDeviceGain, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioDeviceGain, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, gain, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_CloseAudioDevice, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_BindAudioStreams, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, streams, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_streams, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_BindAudioStream, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, SDL_AudioStream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_UnbindAudioStreams, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, streams, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_streams, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_SDL_UnbindAudioStream arginfo_SDL_DestroyAudioStream

#define arginfo_SDL_GetAudioStreamDevice arginfo_SDL_GetAudioStreamProperties

#define arginfo_SDL_PauseAudioStreamDevice arginfo_SDL_FlushAudioStream

#define arginfo_SDL_ResumeAudioStreamDevice arginfo_SDL_FlushAudioStream

#define arginfo_SDL_AudioStreamDevicePaused arginfo_SDL_FlushAudioStream

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_SDL_OpenAudioDeviceStream, 0, 3, SDL_AudioStream, 1)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, spec, SDL_AudioSpec, 1)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_SetAudioPostmixCallback, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, devid, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_LoadWAV_IO, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, src, SDL_IOStream, 0)
	ZEND_ARG_TYPE_INFO(0, closeio, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, spec, SDL_AudioSpec, 0)
	ZEND_ARG_TYPE_INFO(1, audio_buf, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, audio_len, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_LoadWAV, 0, 4, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, spec, SDL_AudioSpec, 0)
	ZEND_ARG_TYPE_INFO(1, audio_buf, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, audio_len, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_MixAudio, 0, 5, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(1, dst, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, volume, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_ConvertAudioSamples, 0, 6, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, src_spec, SDL_AudioSpec, 0)
	ZEND_ARG_TYPE_INFO(0, src_data, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, src_len, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dst_spec, SDL_AudioSpec, 0)
	ZEND_ARG_TYPE_INFO(1, dst_data, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, dst_len, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_SDL_IsAudioDevicePhysical arginfo_SDL_PauseAudioDevice

#define arginfo_SDL_IsAudioDevicePlayback arginfo_SDL_PauseAudioDevice

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetAudioFormatName, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_SDL_GetSilenceValueForFormat, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_SDL_AudioStream___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_SDL_AudioStream_pointer arginfo_SDL_GetNumAudioDrivers

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_SDL_AudioStream_fromPointer, 0, 1, IS_STATIC, 1)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_SDL_AudioSpec___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, format, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, channels, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, freq, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_FUNCTION(SDL_DEFINE_AUDIO_FORMAT);
ZEND_FUNCTION(SDL_AUDIO_BITSIZE);
ZEND_FUNCTION(SDL_AUDIO_BYTESIZE);
ZEND_FUNCTION(SDL_AUDIO_ISFLOAT);
ZEND_FUNCTION(SDL_AUDIO_ISBIGENDIAN);
ZEND_FUNCTION(SDL_AUDIO_ISLITTLEENDIAN);
ZEND_FUNCTION(SDL_AUDIO_ISSIGNED);
ZEND_FUNCTION(SDL_AUDIO_ISINT);
ZEND_FUNCTION(SDL_AUDIO_ISUNSIGNED);
ZEND_FUNCTION(SDL_AUDIO_FRAMESIZE);
ZEND_FUNCTION(SDL_GetNumAudioDrivers);
ZEND_FUNCTION(SDL_GetAudioDriver);
ZEND_FUNCTION(SDL_GetCurrentAudioDriver);
ZEND_FUNCTION(SDL_GetAudioPlaybackDevices);
ZEND_FUNCTION(SDL_GetAudioRecordingDevices);
ZEND_FUNCTION(SDL_GetAudioDeviceName);
ZEND_FUNCTION(SDL_GetAudioDeviceFormat);
ZEND_FUNCTION(SDL_GetAudioDeviceChannelMap);
ZEND_FUNCTION(SDL_CreateAudioStream);
ZEND_FUNCTION(SDL_GetAudioStreamProperties);
ZEND_FUNCTION(SDL_GetAudioStreamFormat);
ZEND_FUNCTION(SDL_SetAudioStreamFormat);
ZEND_FUNCTION(SDL_GetAudioStreamFrequencyRatio);
ZEND_FUNCTION(SDL_SetAudioStreamFrequencyRatio);
ZEND_FUNCTION(SDL_GetAudioStreamGain);
ZEND_FUNCTION(SDL_SetAudioStreamGain);
ZEND_FUNCTION(SDL_GetAudioStreamInputChannelMap);
ZEND_FUNCTION(SDL_GetAudioStreamOutputChannelMap);
ZEND_FUNCTION(SDL_SetAudioStreamInputChannelMap);
ZEND_FUNCTION(SDL_SetAudioStreamOutputChannelMap);
ZEND_FUNCTION(SDL_PutAudioStreamData);
#if SDL_VERSION_ATLEAST(3, 4, 0)
ZEND_FUNCTION(SDL_PutAudioStreamDataNoCopy);
ZEND_FUNCTION(SDL_PutAudioStreamPlanarData);
#endif
ZEND_FUNCTION(SDL_GetAudioStreamData);
ZEND_FUNCTION(SDL_GetAudioStreamAvailable);
ZEND_FUNCTION(SDL_GetAudioStreamQueued);
ZEND_FUNCTION(SDL_FlushAudioStream);
ZEND_FUNCTION(SDL_ClearAudioStream);
ZEND_FUNCTION(SDL_LockAudioStream);
ZEND_FUNCTION(SDL_UnlockAudioStream);
ZEND_FUNCTION(SDL_SetAudioStreamGetCallback);
ZEND_FUNCTION(SDL_SetAudioStreamPutCallback);
ZEND_FUNCTION(SDL_DestroyAudioStream);
ZEND_FUNCTION(SDL_OpenAudioDevice);
ZEND_FUNCTION(SDL_PauseAudioDevice);
ZEND_FUNCTION(SDL_ResumeAudioDevice);
ZEND_FUNCTION(SDL_AudioDevicePaused);
ZEND_FUNCTION(SDL_GetAudioDeviceGain);
ZEND_FUNCTION(SDL_SetAudioDeviceGain);
ZEND_FUNCTION(SDL_CloseAudioDevice);
ZEND_FUNCTION(SDL_BindAudioStreams);
ZEND_FUNCTION(SDL_BindAudioStream);
ZEND_FUNCTION(SDL_UnbindAudioStreams);
ZEND_FUNCTION(SDL_UnbindAudioStream);
ZEND_FUNCTION(SDL_GetAudioStreamDevice);
ZEND_FUNCTION(SDL_PauseAudioStreamDevice);
ZEND_FUNCTION(SDL_ResumeAudioStreamDevice);
ZEND_FUNCTION(SDL_AudioStreamDevicePaused);
ZEND_FUNCTION(SDL_OpenAudioDeviceStream);
ZEND_FUNCTION(SDL_SetAudioPostmixCallback);
ZEND_FUNCTION(SDL_LoadWAV_IO);
ZEND_FUNCTION(SDL_LoadWAV);
ZEND_FUNCTION(SDL_MixAudio);
ZEND_FUNCTION(SDL_ConvertAudioSamples);
ZEND_FUNCTION(SDL_IsAudioDevicePhysical);
ZEND_FUNCTION(SDL_IsAudioDevicePlayback);
ZEND_FUNCTION(SDL_GetAudioFormatName);
ZEND_FUNCTION(SDL_GetSilenceValueForFormat);
ZEND_METHOD(SDL_AudioStream, __construct);
ZEND_METHOD(SDL_AudioStream, pointer);
ZEND_METHOD(SDL_AudioStream, fromPointer);
ZEND_METHOD(SDL_AudioSpec, __construct);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(SDL_DEFINE_AUDIO_FORMAT, arginfo_SDL_DEFINE_AUDIO_FORMAT)
	ZEND_FE(SDL_AUDIO_BITSIZE, arginfo_SDL_AUDIO_BITSIZE)
	ZEND_FE(SDL_AUDIO_BYTESIZE, arginfo_SDL_AUDIO_BYTESIZE)
	ZEND_FE(SDL_AUDIO_ISFLOAT, arginfo_SDL_AUDIO_ISFLOAT)
	ZEND_FE(SDL_AUDIO_ISBIGENDIAN, arginfo_SDL_AUDIO_ISBIGENDIAN)
	ZEND_FE(SDL_AUDIO_ISLITTLEENDIAN, arginfo_SDL_AUDIO_ISLITTLEENDIAN)
	ZEND_FE(SDL_AUDIO_ISSIGNED, arginfo_SDL_AUDIO_ISSIGNED)
	ZEND_FE(SDL_AUDIO_ISINT, arginfo_SDL_AUDIO_ISINT)
	ZEND_FE(SDL_AUDIO_ISUNSIGNED, arginfo_SDL_AUDIO_ISUNSIGNED)
	ZEND_FE(SDL_AUDIO_FRAMESIZE, arginfo_SDL_AUDIO_FRAMESIZE)
	ZEND_FE(SDL_GetNumAudioDrivers, arginfo_SDL_GetNumAudioDrivers)
	ZEND_FE(SDL_GetAudioDriver, arginfo_SDL_GetAudioDriver)
	ZEND_FE(SDL_GetCurrentAudioDriver, arginfo_SDL_GetCurrentAudioDriver)
	ZEND_FE(SDL_GetAudioPlaybackDevices, arginfo_SDL_GetAudioPlaybackDevices)
	ZEND_FE(SDL_GetAudioRecordingDevices, arginfo_SDL_GetAudioRecordingDevices)
	ZEND_FE(SDL_GetAudioDeviceName, arginfo_SDL_GetAudioDeviceName)
	ZEND_FE(SDL_GetAudioDeviceFormat, arginfo_SDL_GetAudioDeviceFormat)
	ZEND_FE(SDL_GetAudioDeviceChannelMap, arginfo_SDL_GetAudioDeviceChannelMap)
	ZEND_FE(SDL_CreateAudioStream, arginfo_SDL_CreateAudioStream)
	ZEND_FE(SDL_GetAudioStreamProperties, arginfo_SDL_GetAudioStreamProperties)
	ZEND_FE(SDL_GetAudioStreamFormat, arginfo_SDL_GetAudioStreamFormat)
	ZEND_FE(SDL_SetAudioStreamFormat, arginfo_SDL_SetAudioStreamFormat)
	ZEND_FE(SDL_GetAudioStreamFrequencyRatio, arginfo_SDL_GetAudioStreamFrequencyRatio)
	ZEND_FE(SDL_SetAudioStreamFrequencyRatio, arginfo_SDL_SetAudioStreamFrequencyRatio)
	ZEND_FE(SDL_GetAudioStreamGain, arginfo_SDL_GetAudioStreamGain)
	ZEND_FE(SDL_SetAudioStreamGain, arginfo_SDL_SetAudioStreamGain)
	ZEND_FE(SDL_GetAudioStreamInputChannelMap, arginfo_SDL_GetAudioStreamInputChannelMap)
	ZEND_FE(SDL_GetAudioStreamOutputChannelMap, arginfo_SDL_GetAudioStreamOutputChannelMap)
	ZEND_FE(SDL_SetAudioStreamInputChannelMap, arginfo_SDL_SetAudioStreamInputChannelMap)
	ZEND_FE(SDL_SetAudioStreamOutputChannelMap, arginfo_SDL_SetAudioStreamOutputChannelMap)
	ZEND_FE(SDL_PutAudioStreamData, arginfo_SDL_PutAudioStreamData)
#if SDL_VERSION_ATLEAST(3, 4, 0)
	ZEND_FE(SDL_PutAudioStreamDataNoCopy, arginfo_SDL_PutAudioStreamDataNoCopy)
	ZEND_FE(SDL_PutAudioStreamPlanarData, arginfo_SDL_PutAudioStreamPlanarData)
#endif
	ZEND_FE(SDL_GetAudioStreamData, arginfo_SDL_GetAudioStreamData)
	ZEND_FE(SDL_GetAudioStreamAvailable, arginfo_SDL_GetAudioStreamAvailable)
	ZEND_FE(SDL_GetAudioStreamQueued, arginfo_SDL_GetAudioStreamQueued)
	ZEND_FE(SDL_FlushAudioStream, arginfo_SDL_FlushAudioStream)
	ZEND_FE(SDL_ClearAudioStream, arginfo_SDL_ClearAudioStream)
	ZEND_FE(SDL_LockAudioStream, arginfo_SDL_LockAudioStream)
	ZEND_FE(SDL_UnlockAudioStream, arginfo_SDL_UnlockAudioStream)
	ZEND_FE(SDL_SetAudioStreamGetCallback, arginfo_SDL_SetAudioStreamGetCallback)
	ZEND_FE(SDL_SetAudioStreamPutCallback, arginfo_SDL_SetAudioStreamPutCallback)
	ZEND_FE(SDL_DestroyAudioStream, arginfo_SDL_DestroyAudioStream)
	ZEND_FE(SDL_OpenAudioDevice, arginfo_SDL_OpenAudioDevice)
	ZEND_FE(SDL_PauseAudioDevice, arginfo_SDL_PauseAudioDevice)
	ZEND_FE(SDL_ResumeAudioDevice, arginfo_SDL_ResumeAudioDevice)
	ZEND_FE(SDL_AudioDevicePaused, arginfo_SDL_AudioDevicePaused)
	ZEND_FE(SDL_GetAudioDeviceGain, arginfo_SDL_GetAudioDeviceGain)
	ZEND_FE(SDL_SetAudioDeviceGain, arginfo_SDL_SetAudioDeviceGain)
	ZEND_FE(SDL_CloseAudioDevice, arginfo_SDL_CloseAudioDevice)
	ZEND_FE(SDL_BindAudioStreams, arginfo_SDL_BindAudioStreams)
	ZEND_FE(SDL_BindAudioStream, arginfo_SDL_BindAudioStream)
	ZEND_FE(SDL_UnbindAudioStreams, arginfo_SDL_UnbindAudioStreams)
	ZEND_FE(SDL_UnbindAudioStream, arginfo_SDL_UnbindAudioStream)
	ZEND_FE(SDL_GetAudioStreamDevice, arginfo_SDL_GetAudioStreamDevice)
	ZEND_FE(SDL_PauseAudioStreamDevice, arginfo_SDL_PauseAudioStreamDevice)
	ZEND_FE(SDL_ResumeAudioStreamDevice, arginfo_SDL_ResumeAudioStreamDevice)
	ZEND_FE(SDL_AudioStreamDevicePaused, arginfo_SDL_AudioStreamDevicePaused)
	ZEND_FE(SDL_OpenAudioDeviceStream, arginfo_SDL_OpenAudioDeviceStream)
	ZEND_FE(SDL_SetAudioPostmixCallback, arginfo_SDL_SetAudioPostmixCallback)
	ZEND_FE(SDL_LoadWAV_IO, arginfo_SDL_LoadWAV_IO)
	ZEND_FE(SDL_LoadWAV, arginfo_SDL_LoadWAV)
	ZEND_FE(SDL_MixAudio, arginfo_SDL_MixAudio)
	ZEND_FE(SDL_ConvertAudioSamples, arginfo_SDL_ConvertAudioSamples)
	ZEND_FE(SDL_IsAudioDevicePhysical, arginfo_SDL_IsAudioDevicePhysical)
	ZEND_FE(SDL_IsAudioDevicePlayback, arginfo_SDL_IsAudioDevicePlayback)
	ZEND_FE(SDL_GetAudioFormatName, arginfo_SDL_GetAudioFormatName)
	ZEND_FE(SDL_GetSilenceValueForFormat, arginfo_SDL_GetSilenceValueForFormat)
	ZEND_FE_END
};

static const zend_function_entry class_SDL_AudioStream_methods[] = {
	ZEND_ME(SDL_AudioStream, __construct, arginfo_class_SDL_AudioStream___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(SDL_AudioStream, pointer, arginfo_class_SDL_AudioStream_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(SDL_AudioStream, fromPointer, arginfo_class_SDL_AudioStream_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_SDL_AudioSpec_methods[] = {
	ZEND_ME(SDL_AudioSpec, __construct, arginfo_class_SDL_AudioSpec___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_SDL_audio_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("SDL_AUDIO_MASK_BITSIZE", SDL_AUDIO_MASK_BITSIZE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_MASK_FLOAT", SDL_AUDIO_MASK_FLOAT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_MASK_BIG_ENDIAN", SDL_AUDIO_MASK_BIG_ENDIAN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_MASK_SIGNED", SDL_AUDIO_MASK_SIGNED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_UNKNOWN", SDL_AUDIO_UNKNOWN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_U8", SDL_AUDIO_U8, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S8", SDL_AUDIO_S8, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S16LE", SDL_AUDIO_S16LE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S16BE", SDL_AUDIO_S16BE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S32LE", SDL_AUDIO_S32LE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S32BE", SDL_AUDIO_S32BE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_F32LE", SDL_AUDIO_F32LE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_F32BE", SDL_AUDIO_F32BE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S16", SDL_AUDIO_S16, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_S32", SDL_AUDIO_S32, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_F32", SDL_AUDIO_F32, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK", SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("SDL_AUDIO_DEVICE_DEFAULT_RECORDING", SDL_AUDIO_DEVICE_DEFAULT_RECORDING, CONST_PERSISTENT);
#if SDL_VERSION_ATLEAST(3, 4, 0)
	REGISTER_STRING_CONSTANT("SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN", SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN, CONST_PERSISTENT);
#endif
}

static zend_class_entry *register_class_SDL_AudioStream(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SDL_AudioStream", class_SDL_AudioStream_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_SDL_AudioSpec(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "SDL_AudioSpec", class_SDL_AudioSpec_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_format_default_value;
	ZVAL_LONG(&property_format_default_value, 0);
	zend_string *property_format_name = zend_string_init("format", sizeof("format") - 1, 1);
	zend_declare_typed_property(class_entry, property_format_name, &property_format_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_format_name);

	zval property_channels_default_value;
	ZVAL_LONG(&property_channels_default_value, 0);
	zend_string *property_channels_name = zend_string_init("channels", sizeof("channels") - 1, 1);
	zend_declare_typed_property(class_entry, property_channels_name, &property_channels_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_channels_name);

	zval property_freq_default_value;
	ZVAL_LONG(&property_freq_default_value, 0);
	zend_string *property_freq_name = zend_string_init("freq", sizeof("freq") - 1, 1);
	zend_declare_typed_property(class_entry, property_freq_name, &property_freq_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_freq_name);

	return class_entry;
}
