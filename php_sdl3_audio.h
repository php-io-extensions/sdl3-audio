#ifndef PHP_SDL3_AUDIO_H
#define PHP_SDL3_AUDIO_H

extern zend_module_entry sdl3_audio_module_entry;
#define phpext_sdl3_audio_ptr &sdl3_audio_module_entry

#define PHP_SDL3_AUDIO_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_SDL3_AUDIO)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
