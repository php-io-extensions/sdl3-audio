<?php

declare(strict_types=1);

// Plays 1 s of 440 Hz on the real default output through a get callback. Excluded by default;
// run with --group=hardware. phpunit.xml forces the dummy output, so it is lifted here.

it('plays a 440 Hz tone on the default output for one second', function () {
    putenv('SDL_AUDIO_DRIVER');
    expect(SDL_Init(SDL_INIT_AUDIO))->toBeTrue()
        ->and(SDL_GetCurrentAudioDriver())->not->toBe('dummy');

    $phase = 0.0;
    $frames = 0;
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, new SDL_AudioSpec(SDL_AUDIO_F32, 1, 48000),
        function (SDL_AudioStream $s, int $additional) use (&$phase, &$frames) {
            $samples = '';
            for ($i = 0; $i < intdiv($additional, 4); $i++) {
                $samples .= pack('g', 0.2 * sin($phase));
                $phase += 2 * M_PI * 440 / 48000;
            }
            $frames += intdiv($additional, 4);
            SDL_PutAudioStreamData($s, $samples, strlen($samples));
        });
    SDL_ResumeAudioStreamDevice($stream);
    $end = microtime(true) + 1.0;
    while (microtime(true) < $end) {
    }
    SDL_DestroyAudioStream($stream);
    SDL_Quit();

    expect($frames)->toBeGreaterThan(40000);
})->group('hardware');
