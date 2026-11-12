---
type: Module
title: Handles and ext-sdl3
description: How sdl3_audio builds on ext-sdl3's installed headers, boxes SDL_AudioStream in ext-sdl3's identity table, and learns that audio went down.
resource: src/runtime.h
tags: [sdl3-audio, sdl3, handles]
status: draft
generated: { by: claude-opus/5.5, at: 2026-11-11T00:00:00Z }
sources:
  - id: runtime
    resource: src/runtime.h
    title: includes php_sdl3_api.h
  - id: config
    resource: config.m4
    title: finds ext-sdl3's headers
  - id: audio
    resource: src/SDL_audio.c
    title: SDL_AudioStream, quit hook
---

# The dependency

ext-sdl3 0.11.2 installs `php_sdl3_api.h` and `src/runtime.h` into `$(php-config --include-dir)/ext/sdl3/`. `config.m4` stops with "sdl3-audio needs ext-sdl3 installed first" when the header is missing, and adds that directory to the include path. The module declares `ZEND_MOD_REQUIRED("sdl3")`; PHP refuses to load it without sdl3 ("required module \"sdl3\" is not loaded"). ext-sdl3's functions resolve against the loaded `sdl3.so`: `-undefined dynamic_lookup` on macOS, PHP's `RTLD_GLOBAL` on Linux (proven on the Pi).[^config]

# SDL_AudioStream

`sdl3_handle_setup` and `SDL3_POINTER_METHODS`: final, not constructible, cloneable or serializable, `pointer()` / `fromPointer()`, one PHP object per stream per thread through `sdl3_box`. A released stream is NULL to SDL, which refuses it. `SDL_DestroyAudioStream` releases the object and drops the stream's callback records.[^audio]

# Audio going down

`SDL_QuitSubSystem` and `SDL_Quit` in ext-sdl3 run hooks registered with `sdl3_add_audio_quit_hooks`. sdl3_audio registers two pairs: callbacks (before: waiting requests withdraw; after: records dropped, held callables released) and streams (after: `sdl3_release_all(SDL_AudioStream)`, since SDL destroyed every stream).[^audio]

[^config]: config
[^audio]: audio
