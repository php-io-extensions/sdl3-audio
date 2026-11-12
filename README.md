# sdl3-audio

1:1 PHP bindings of SDL 3's audio API, `SDL_audio.h`: devices, audio streams, stream and postmix callbacks, WAV loading, mixing and conversion. 58 / 58 functions on SDL 3.4, 56 / 56 on SDL 3.2 ([SUPPORT.md](SUPPORT.md)). Version 0.11.0. Linux and macOS.

Built on [ext-sdl3](https://github.com/php-io-extensions/sdl3): `SDL_Init`, `SDL_GetError`, properties and `SDL_IOStream` come from it, and an `SDL_AudioStream` is one of its handles.

## Requirements

- ext-sdl3 0.11.2 or newer, installed into the same PHP first
- SDL 3.2 or newer
- PHP 8.4, NTS or ZTS
- macOS: `brew install sdl3`
- Debian trixie and Raspberry Pi OS: `apt install libsdl3-dev`

## Install

```bash
./install-macos.sh              # Homebrew php@8.4 and php@8.4-zts
./install-debian-trixie.sh      # Debian trixie / Raspberry Pi OS
```

Each installer stops if ext-sdl3 is not loaded. It writes `30-sdl3_audio.ini`, which loads after `30-sdl3.ini`.

## Names

Function, constant and class names are the C names, with ext-sdl3's translations: a list and its C count are separate parameters, bytes are strings with their C length, out-parameters are by reference, `SDL_AudioSpec` is a class with `format`, `channels` and `freq`. Failure is `false` (or `0`, `-1`, `null` as SDL returns it) and `SDL_GetError()`.

## Playing a tone

```php
SDL_Init(SDL_INIT_AUDIO) || throw new RuntimeException(SDL_GetError());

$phase = 0.0;
$stream = SDL_OpenAudioDeviceStream(
    SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
    new SDL_AudioSpec(SDL_AUDIO_F32, 1, 48000),
    function (SDL_AudioStream $stream, int $additional, int $total) use (&$phase) {
        $samples = '';
        for ($i = 0; $i < intdiv($additional, 4); $i++) {
            $samples .= pack('g', 0.2 * sin($phase));
            $phase += 2 * M_PI * 440 / 48000;
        }
        SDL_PutAudioStreamData($stream, $samples, strlen($samples));
    },
);
SDL_ResumeAudioStreamDevice($stream);

$end = microtime(true) + 1.0;
while (microtime(true) < $end) {
    // PHP code keeps running: SDL's requests are served at the VM's interrupt points.
}
SDL_DestroyAudioStream($stream);
SDL_Quit();
```

## Callbacks

SDL calls stream and postmix callbacks on its audio thread. The binding runs the PHP callable on the thread that set it, at that thread's next VM interrupt point (a loop iteration, a function call), and SDL's thread waits for it as long as the requested audio lasts. A thread that sleeps or sits in a long C call misses its turn, and SDL plays what it has. SDL calls the callable makes run on SDL's waiting thread, which holds the stream's lock. When PHP itself calls `SDL_GetAudioStreamData` or `SDL_PutAudioStreamData`, the callback runs inline.

Do not destroy a stream inside its own callback (SDL's rule). `SDL_QuitSubSystem(SDL_INIT_AUDIO)` and `SDL_Quit()` release every `SDL_AudioStream` object and the callables the binding held.

## SDL 3.2

`SDL_PutAudioStreamDataNoCopy`, `SDL_PutAudioStreamPlanarData` and `SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN` exist only when built against SDL 3.4. On SDL 3.2, `SDL_GetAudioDeviceChannelMap` and `SDL_GetAudioStream{Input,Output}ChannelMap` crash inside SDL when no channel map is set; fixed in SDL 3.4.0.

## Tests

```bash
composer install
zhp -d memory_limit=128M vendor/bin/pest                    # SDL's dummy output
zhp -d memory_limit=128M vendor/bin/pest --group=hardware   # a tone on the real output
zhp scripts/support.php --check
```

## License

MIT. See [LICENSE](LICENSE).
