<?php

declare(strict_types=1);

beforeEach(fn () => expect(SDL_Init(SDL_INIT_AUDIO))->toBeTrue());
afterEach(fn () => SDL_Quit());

it('opens a logical device on the default playback device and closes it', function () {
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);

    expect($device)->toBeGreaterThan(0)
        ->and(SDL_IsAudioDevicePhysical($device))->toBeFalse()
        ->and(SDL_IsAudioDevicePlayback($device))->toBeTrue();

    SDL_CloseAudioDevice($device);
});

it('opens with a requested spec', function () {
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_F32, 2, 48000));

    expect($device)->toBeGreaterThan(0);
    SDL_CloseAudioDevice($device);
});

it('pauses, resumes and reads back pause state and gain', function () {
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);

    expect(SDL_AudioDevicePaused($device))->toBeFalse()
        ->and(SDL_PauseAudioDevice($device))->toBeTrue()
        ->and(SDL_AudioDevicePaused($device))->toBeTrue()
        ->and(SDL_ResumeAudioDevice($device))->toBeTrue()
        ->and(SDL_AudioDevicePaused($device))->toBeFalse()
        ->and(SDL_GetAudioDeviceGain($device))->toBe(1.0)
        ->and(SDL_SetAudioDeviceGain($device, 0.25))->toBeTrue()
        ->and(SDL_GetAudioDeviceGain($device))->toBe(0.25);

    SDL_CloseAudioDevice($device);
});

it('binds and unbinds one stream and a list of streams', function () {
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);
    $a = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 1, 8000), null);
    $b = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 1, 8000), null);

    expect(SDL_BindAudioStream($device, $a))->toBeTrue()
        ->and(SDL_GetAudioStreamDevice($a))->toBe($device);
    SDL_UnbindAudioStream($a);
    expect(SDL_GetAudioStreamDevice($a))->toBe(0)
        ->and(SDL_BindAudioStreams($device, [$a, $b], 2))->toBeTrue()
        ->and(SDL_GetAudioStreamDevice($b))->toBe($device);
    SDL_UnbindAudioStreams([$a, $b], 2);
    expect(SDL_GetAudioStreamDevice($a))->toBe(0)
        ->and(SDL_GetAudioStreamDevice($b))->toBe(0);

    SDL_CloseAudioDevice($device);
});

it('refuses a stream count past the list', function () {
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);
    $a = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 1, 8000), null);

    expect(fn () => SDL_BindAudioStreams($device, [$a], 2))->toThrow(ValueError::class)
        ->and(fn () => SDL_UnbindAudioStreams([$a], 2))->toThrow(ValueError::class);
});

it('drains a stream opened on the dummy device', function () {
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000), null);
    SDL_PutAudioStreamData($stream, str_repeat("\0", 1600), 1600);

    expect(SDL_AudioStreamDevicePaused($stream))->toBeTrue()
        ->and(SDL_ResumeAudioStreamDevice($stream))->toBeTrue()
        ->and(SDL_AudioStreamDevicePaused($stream))->toBeFalse();
    usleep(300_000);
    expect(SDL_GetAudioStreamQueued($stream))->toBeLessThan(1600)
        ->and(SDL_PauseAudioStreamDevice($stream))->toBeTrue();

    SDL_DestroyAudioStream($stream);
});

it('answers 0 and an SDL error for a device it cannot open', function () {
    expect(SDL_OpenAudioDevice(12345, null))->toBe(0)
        ->and(SDL_GetError())->not->toBe('');
});
