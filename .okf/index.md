---
okf_version: "0.2"
---

# ext-sdl3-audio

1:1 PHP bindings of SDL 3's `SDL_audio.h`, built on ext-sdl3's object model. 58 / 58 functions on SDL 3.4, 56 / 56 on SDL 3.2. Version 0.11.0. Linux and macOS.

# API

* [Bindings](api/bindings.md) — Functions by group, the translations, what exists only in SDL 3.4.

# Architecture

* [Handles and ext-sdl3](architecture/handles.md) — `php_sdl3_api.h`, `SDL_AudioStream` in ext-sdl3's identity table, the audio-quit hooks.
* [Callbacks](architecture/callbacks.md) — Owner-thread serving, deadlines, forwarding SDL calls to the waiting audio thread, request end, quit, fork.

# Runbooks

* [Build, install, test](runbooks/build.md) — Mac and Pi, ext-sdl3 first, probe builds, the hardware group, coverage.
