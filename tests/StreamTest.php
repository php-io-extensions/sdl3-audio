<?php

declare(strict_types=1);

beforeEach(fn () => expect(SDL_Init(SDL_INIT_AUDIO))->toBeTrue());
afterEach(fn () => SDL_Quit());

it('round-trips bytes through a stream', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 1, 48000), spec(SDL_AUDIO_S16, 1, 48000));

    expect($stream)->toBeInstanceOf(SDL_AudioStream::class)
        ->and(SDL_PutAudioStreamData($stream, str_repeat("\x01\x00", 480), 960))->toBeTrue()
        ->and(SDL_FlushAudioStream($stream))->toBeTrue()
        ->and(SDL_GetAudioStreamAvailable($stream))->toBe(960)
        ->and(SDL_GetAudioStreamData($stream, $buf, 4096))->toBe(960)
        ->and($buf)->toBe(str_repeat("\x01\x00", 480))
        ->and(SDL_GetAudioStreamAvailable($stream))->toBe(0);
});

it('gives one object per stream and releases it on destroy', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));

    expect(SDL_AudioStream::fromPointer($stream->pointer()))->toBe($stream)
        ->and(SDL_AudioStream::fromPointer(0))->toBeNull();

    SDL_DestroyAudioStream($stream);

    expect($stream->pointer())->toBe(0)
        ->and(SDL_GetAudioStreamAvailable($stream))->toBe(-1)
        ->and(SDL_GetError())->not->toBe('');
});

it('cannot be constructed, cloned or serialized', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));

    expect(fn () => new SDL_AudioStream())->toThrow(Error::class)
        ->and(fn () => clone $stream)->toThrow(Error::class)
        ->and(fn () => serialize($stream))->toThrow(Exception::class);
});

it('reads back and changes the formats', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 2, 44100), spec(SDL_AUDIO_F32, 2, 48000));
    $src = new SDL_AudioSpec();
    $dst = new SDL_AudioSpec();

    expect(SDL_GetAudioStreamFormat($stream, $src, $dst))->toBeTrue()
        ->and([$src->format, $src->channels, $src->freq])->toBe([SDL_AUDIO_S16, 2, 44100])
        ->and([$dst->format, $dst->channels, $dst->freq])->toBe([SDL_AUDIO_F32, 2, 48000])
        ->and(SDL_SetAudioStreamFormat($stream, spec(SDL_AUDIO_U8, 1, 8000), null))->toBeTrue()
        ->and(SDL_GetAudioStreamFormat($stream, $src, null))->toBeTrue()
        ->and([$src->format, $src->channels, $src->freq])->toBe([SDL_AUDIO_U8, 1, 8000]);
});

it('reads back and changes gain and frequency ratio', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_F32, 1, 48000), spec(SDL_AUDIO_F32, 1, 48000));

    expect(SDL_GetAudioStreamGain($stream))->toBe(1.0)
        ->and(SDL_SetAudioStreamGain($stream, 0.5))->toBeTrue()
        ->and(SDL_GetAudioStreamGain($stream))->toBe(0.5)
        ->and(SDL_GetAudioStreamFrequencyRatio($stream))->toBe(1.0)
        ->and(SDL_SetAudioStreamFrequencyRatio($stream, 2.0))->toBeTrue()
        ->and(SDL_GetAudioStreamFrequencyRatio($stream))->toBe(2.0);
});

it('reads back and changes both channel maps', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 2, 48000), spec(SDL_AUDIO_S16, 2, 48000));

    expect(SDL_SetAudioStreamInputChannelMap($stream, [1, 0], 2))->toBeTrue()
        ->and(SDL_GetAudioStreamInputChannelMap($stream, $count))->toBe([1, 0])
        ->and($count)->toBe(2)
        ->and(SDL_SetAudioStreamOutputChannelMap($stream, [1, 0], 2))->toBeTrue()
        ->and(SDL_GetAudioStreamOutputChannelMap($stream, $count))->toBe([1, 0])
        ->and(SDL_SetAudioStreamInputChannelMap($stream, null, 2))->toBeTrue();
});

it('answers no channel map before one is set or after it is cleared', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 2, 48000), spec(SDL_AUDIO_S16, 2, 48000));

    expect(SDL_GetAudioStreamInputChannelMap($stream, $count))->toBeNull()
        ->and(SDL_GetAudioStreamOutputChannelMap($stream, $count))->toBeNull()
        ->and(SDL_SetAudioStreamInputChannelMap($stream, [1, 0], 2))->toBeTrue()
        ->and(SDL_SetAudioStreamInputChannelMap($stream, null, 2))->toBeTrue()
        ->and(SDL_GetAudioStreamInputChannelMap($stream, $count))->toBeNull();
})->skip(fn () => SDL_GetVersion() < 3004000, 'SDL 3.2 copies a NULL channel map (SIGSEGV); fixed in 3.4.0');

it('refuses a channel-map count past the list', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_S16, 2, 48000), spec(SDL_AUDIO_S16, 2, 48000));

    expect(fn () => SDL_SetAudioStreamInputChannelMap($stream, [1], 2))->toThrow(ValueError::class);
});

it('refuses a put length past the string', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));

    expect(fn () => SDL_PutAudioStreamData($stream, 'ab', 3))
        ->toThrow(ValueError::class, 'SDL_PutAudioStreamData(): Argument #3 ($len) must be between 0 and the length of argument #2 ($buf)');
});

it('counts queued bytes, clears, locks and reads properties', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));
    SDL_PutAudioStreamData($stream, str_repeat("\x80", 100), 100);

    expect(SDL_GetAudioStreamQueued($stream))->toBe(100)
        ->and(SDL_ClearAudioStream($stream))->toBeTrue()
        ->and(SDL_GetAudioStreamQueued($stream))->toBe(0)
        ->and(SDL_LockAudioStream($stream))->toBeTrue()
        ->and(SDL_UnlockAudioStream($stream))->toBeTrue()
        ->and(SDL_GetAudioStreamProperties($stream))->toBeGreaterThan(0);
});

it('releases every stream when audio quits', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));

    SDL_QuitSubSystem(SDL_INIT_AUDIO);

    expect($stream->pointer())->toBe(0);
});

it('puts planar data on SDL 3.4', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 2, 8000), spec(SDL_AUDIO_U8, 2, 8000));

    expect(SDL_PutAudioStreamPlanarData($stream, ['ac', 'bd'], 2, 2))->toBeTrue()
        ->and(SDL_GetAudioStreamData($stream, $buf, 4))->toBe(4)
        ->and($buf)->toBe('abcd');
})->skip(fn () => ! function_exists('SDL_PutAudioStreamPlanarData'), 'SDL < 3.4');
