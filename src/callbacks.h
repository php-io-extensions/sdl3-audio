#ifndef SDL3_AUDIO_CALLBACKS_H
#define SDL3_AUDIO_CALLBACKS_H

#include "runtime.h"

/* Sets (fn a callable) or clears (fn NULL) the stream's get or put callback. */
bool sdl3_audio_set_stream_callback(SDL_AudioStream *stream, bool get, zval *fn);
/* Opens the device stream with fn (a callable or NULL) as its get (playback) or put (recording) callback. */
SDL_AudioStream *sdl3_audio_open_device_stream(SDL_AudioDeviceID devid, const SDL_AudioSpec *spec, zval *fn);
bool sdl3_audio_set_postmix_callback(SDL_AudioDeviceID devid, zval *fn);
#if SDL_VERSION_ATLEAST(3, 4, 0)
/* Puts a copy of buf that SDL reads without copying again; fn (or NULL) runs once SDL is done with it. */
bool sdl3_audio_put_no_copy(SDL_AudioStream *stream, const char *buf, int len, zval *fn);
#endif
/* SDL destroyed the stream: its callbacks are gone. */
void sdl3_audio_stream_gone(SDL_AudioStream *stream);

void sdl3_audio_callbacks_minit(void);
void sdl3_audio_callbacks_rshutdown(void);
/* SDL_QuitSubSystem/SDL_Quit hooks: before, while audio is up; after, once every stream is gone. */
void sdl3_audio_callbacks_quit_before(void);
void sdl3_audio_callbacks_quit_after(void);

#endif
