# Log

## 2026-11-11

* Bundle created with ext-sdl3-audio 0.11.0: every function of `SDL_audio.h`, 58 / 58 on SDL 3.4.20 (Mac), 56 / 56 on 3.2.10 (Pi); 3.4-only surface under `SDL_VERSION_ATLEAST(3, 4, 0)`. Built on ext-sdl3 0.11.2 (`php_sdl3_api.h`, audio-quit hooks; `SDL_INIT_AUDIO`, `SDL_WasInit`, `SDL_IOFromFile` bound there). Callbacks served on the owner thread with SDL calls forwarded to the waiting audio thread. One kept site, `sdl3-audio-length`, with probes. Suite: Mac NTS and ZTS 53 passed, 3 skipped; Pi PHP 8.4.27 ZTS green. [bindings](api/bindings.md), [handles](architecture/handles.md), [callbacks](architecture/callbacks.md), [build](runbooks/build.md).
* Found on the way: SDL 3.2's channel-map getters SIGSEGV with no map set (fixed in 3.4.0); the Pi's `/usr/local` SDL 3.4.9 headers shadowed the distro 3.2.10 under `-I/usr/include` (now `-isystem`).
* README rewritten in the php-io-extensions house layout (badge row, basic usage with a WAV push example, requirements table, installation, API, resources, test suite, contributing). CI added: [build](runbooks/build.md).
