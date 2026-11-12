---
type: Runbook
title: Build, install, test
description: Mac and Pi installs after ext-sdl3, probe builds, the hardware group, coverage.
resource: install-macos.sh
tags: [sdl3-audio, build]
status: draft
generated: { by: claude-opus/5.5, at: 2026-11-11T00:00:00Z }
sources:
  - id: mac
    resource: install-macos.sh
    title: Homebrew installer
  - id: debian
    resource: install-debian-trixie.sh
    title: Debian 13 / Raspberry Pi OS
---

# Mac

Install ext-sdl3 0.11.2+ first (it installs the headers), then `./install-macos.sh` builds into Homebrew `php@8.4` and `php@8.4-zts` and writes `30-sdl3_audio.ini`. Tests: `composer install` (Herd's composer needs `--ignore-platform-req=ext-sdl3`), then `zhp -d memory_limit=128M vendor/bin/pest` and the same with `php84`.[^mac]

# Debian / Pi

Copy both trees (`COPYFILE_DISABLE=1 tar --no-xattrs`, piped through `fnk`), run ext-sdl3's `install-debian-trixie.sh`, then this one. Both compile with `-isystem /usr/include`: GCC drops `-I` for a system directory, and the Pi's SDL 3.4.9 in `/usr/local/include` would otherwise win over the distro 3.2.10 the library comes from (a 3.4-only function then fails to load).[^debian]

# Probes, hardware, coverage

* `SDL3_AUDIO_CONFIGURE=--enable-sdl3-audio-probes ./install-macos.sh`, then `vendor/bin/pest tests/Probes` (each probe shows SIGSEGV with its site off, under libgmalloc). Reinstall without it after.
* `vendor/bin/pest --group=hardware` plays 1 s of 440 Hz on the real default output (the Pi's HDMI speaker).
* `zhp scripts/support.php --check` (also `SupportTest`); `zhp scripts/support.php` rewrites `SUPPORT.md`. On the Pi, run it with `PKG_CONFIG_PATH=/usr/lib/aarch64-linux-gnu/pkgconfig` so it reads the distro header, not `/usr/local`'s.

# CI

* `.github/workflows/ci.yml`: ubuntu-24.04 and macos-15, PHP 8.4 and 8.5, NTS and ZTS. SDL from `libsdl-org/setup-sdl` (3-latest) on Linux, Homebrew on macOS. It checks out `php-io-extensions/sdl3`, builds and `make install`s it (the `.so` and `php_sdl3_api.h`), then builds and installs this module, so the tests find both in `extension_dir`. The suite runs on SDL's dummy output; the hardware group is excluded.

[^mac]: mac
[^debian]: debian
