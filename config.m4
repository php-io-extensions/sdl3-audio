PHP_ARG_ENABLE([sdl3-audio],
  [whether to enable sdl3_audio support],
  [AS_HELP_STRING([--enable-sdl3-audio], [Enable the SDL 3 audio bindings])],
  [no])

PHP_ARG_ENABLE([sdl3-audio-probes],
  [whether to build the sdl3_audio probe switch],
  [AS_HELP_STRING([--enable-sdl3-audio-probes],
    [Build the SDL3_AUDIO_PROBE_OFF switch that tests/Probes drives: env SDL3_AUDIO_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_SDL3_AUDIO" != "no"; then
  if test "$PHP_SDL3_AUDIO_PROBES" != "no"; then
    AC_DEFINE([SDL3_AUDIO_PROBES], [1], [Kept refusal sites can be turned off through env SDL3_AUDIO_PROBE_OFF])
  fi

  dnl sdl3_audio's handles are ext-sdl3 handles: it compiles against sdl3's installed headers.
  if test -n "$PHP_CONFIG"; then
    sdl3_audio_sdl3_inc="`$PHP_CONFIG --include-dir`/ext/sdl3"
  else
    sdl3_audio_sdl3_inc="$phpincludedir/ext/sdl3"
  fi
  if test ! -f "$sdl3_audio_sdl3_inc/php_sdl3_api.h"; then
    AC_MSG_ERROR([sdl3-audio needs ext-sdl3 installed first: $sdl3_audio_sdl3_inc/php_sdl3_api.h not found])
  fi

  PKG_CHECK_MODULES([SDL3], [sdl3 >= 3.2.0])
  PHP_EVAL_INCLINE([$SDL3_CFLAGS])
  PHP_EVAL_LIBLINE([$SDL3_LIBS], [SDL3_AUDIO_SHARED_LIBADD])
  PHP_SUBST([SDL3_AUDIO_SHARED_LIBADD])

  dnl sdl3's symbols (sdl3_box, sdl3_release, its class entries) resolve against the loaded sdl3.so.
  case $host_os in
    darwin*) SDL3_AUDIO_SHARED_LIBADD="$SDL3_AUDIO_SHARED_LIBADD -Wl,-undefined,dynamic_lookup" ;;
  esac

  PHP_NEW_EXTENSION([sdl3_audio],
    [src/sdl3_audio.c src/SDL_audio.c src/callbacks.c],
    [$ext_shared],, [-fvisibility=hidden -I$sdl3_audio_sdl3_inc -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
