<?php

declare(strict_types=1);

beforeEach(fn () => expect(SDL_Init(SDL_INIT_AUDIO))->toBeTrue());
afterEach(fn () => SDL_Quit());

it('lists the compiled-in audio backends and the current one', function () {
    $count = SDL_GetNumAudioDrivers();
    $names = array_map(fn (int $i) => SDL_GetAudioDriver($i), range(0, $count - 1));

    expect($count)->toBeGreaterThan(0)
        ->and($names)->toContain('dummy')
        ->and(SDL_GetAudioDriver($count))->toBeNull()
        ->and(SDL_GetCurrentAudioDriver())->toBe('dummy');
});

it('lists playback devices with their count', function () {
    $ids = SDL_GetAudioPlaybackDevices($count);

    expect($ids)->toBeArray()->not->toBeEmpty()
        ->and($count)->toBe(count($ids))
        ->and(SDL_GetAudioDeviceName($ids[0]))->toBeString()
        ->and(SDL_IsAudioDevicePlayback($ids[0]))->toBeTrue()
        ->and(SDL_IsAudioDevicePhysical($ids[0]))->toBeTrue();
});

it('lists recording devices with their count', function () {
    $ids = SDL_GetAudioRecordingDevices($count);

    expect($ids)->toBeArray()->and($count)->toBe(count($ids));
});

it('fills the device format into the given spec', function () {
    $spec = new SDL_AudioSpec();

    expect(SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, $spec, $frames))->toBeTrue()
        ->and($spec->freq)->toBeGreaterThan(0)
        ->and($spec->channels)->toBeGreaterThan(0)
        ->and($frames)->toBeGreaterThan(0);
});

it('answers no channel map for a device in SDL\'s default order, with the count SDL sets', function () {
    $count = -1;
    $spec = new SDL_AudioSpec();
    SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, $spec, $frames);

    expect(SDL_GetAudioDeviceChannelMap(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, $count))->toBeNull()
        ->and($count)->toBe($spec->channels);
})->skip(fn () => SDL_GetVersion() < 3004000, 'SDL 3.2 copies a NULL channel map (SIGSEGV); fixed in 3.4.0');

it('answers false and an SDL error for a device id SDL does not know', function () {
    $spec = new SDL_AudioSpec();

    expect(SDL_GetAudioDeviceFormat(12345, $spec, $frames))->toBeFalse()
        ->and(SDL_GetError())->not->toBe('')
        ->and(SDL_GetAudioDeviceName(12345))->toBeNull();
});
