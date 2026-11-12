# Security Policy

## Supported versions

ext-sdl3-audio is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in
the next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/sdl3-audio](https://github.com/php-io-extensions/sdl3-audio) repository's
**Security** tab. If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, SDL version and audio output,
and the smallest PHP script that shows it.

## Scope

In scope: memory safety of the bindings themselves — a PHP call that makes the extension read
or write memory it does not own, or a callback that runs PHP on SDL's audio thread.

Out of scope: crashes inside SDL that the same call crashes on in C (SDL 3.2's channel-map
getters with no map set are one), and addresses passed to `SDL_AudioStream::fromPointer()`,
which are trusted.
