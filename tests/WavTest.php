<?php

declare(strict_types=1);

const TONE = __DIR__.'/Fixtures/tone.wav';

if (! file_exists(TONE)) {
    require __DIR__.'/Fixtures/make-tone.php';
}

it('loads a WAV file', function () {
    $spec = new SDL_AudioSpec();

    expect(SDL_LoadWAV(TONE, $spec, $buf, $len))->toBeTrue()
        ->and([$spec->format, $spec->channels, $spec->freq])->toBe([SDL_AUDIO_S16LE, 1, 8000])
        ->and($len)->toBe(16000)
        ->and($buf)->toBe(substr((string) file_get_contents(TONE), 44));
});

it('loads a WAV from an ext-sdl3 IOStream and closes it', function () {
    $io = SDL_IOFromFile(TONE, 'rb');
    $spec = new SDL_AudioSpec();

    expect(SDL_LoadWAV_IO($io, true, $spec, $buf, $len))->toBeTrue()
        ->and([$spec->format, $spec->channels, $spec->freq])->toBe([SDL_AUDIO_S16LE, 1, 8000])
        ->and($len)->toBe(16000)
        ->and(strlen($buf))->toBe(16000)
        ->and($io->pointer())->toBe(0);
});

it('leaves the IOStream open when closeio is false', function () {
    $io = SDL_IOFromFile(TONE, 'rb');
    $spec = new SDL_AudioSpec();

    expect(SDL_LoadWAV_IO($io, false, $spec, $buf, $len))->toBeTrue()
        ->and($io->pointer())->not->toBe(0);
    SDL_CloseIO($io);
});

it('answers false and an SDL error for a file that is not there', function () {
    $spec = new SDL_AudioSpec();

    expect(SDL_LoadWAV(__DIR__.'/Fixtures/missing.wav', $spec, $buf, $len))->toBeFalse()
        ->and(SDL_GetError())->not->toBe('')
        ->and($buf)->toBeNull();
});

it('mixes into the destination string', function () {
    $dst = pack('v*', 1, 2, 3);

    expect(SDL_MixAudio($dst, pack('v*', 1, 1, 1), SDL_AUDIO_S16LE, 6, 1.0))->toBeTrue()
        ->and(unpack('v*', $dst))->toBe([1 => 2, 2 => 3, 3 => 4]);
});

it('refuses a mix length past either string', function () {
    $dst = 'ab';

    expect(fn () => SDL_MixAudio($dst, 'abcd', SDL_AUDIO_U8, 3, 1.0))->toThrow(ValueError::class)
        ->and(fn () => SDL_MixAudio($dst, 'a', SDL_AUDIO_U8, 2, 1.0))->toThrow(ValueError::class);
});

it('converts samples between specs', function () {
    expect(SDL_ConvertAudioSamples(spec(SDL_AUDIO_U8, 1, 8000), "\x80\x80\x80\x80", 4, spec(SDL_AUDIO_S16LE, 1, 8000), $out, $len))->toBeTrue()
        ->and($len)->toBe(8)
        ->and($out)->toBe(str_repeat("\0", 8));
});

it('refuses a conversion length past the string', function () {
    expect(fn () => SDL_ConvertAudioSamples(spec(SDL_AUDIO_U8, 1, 8000), 'ab', 3, spec(SDL_AUDIO_S16LE, 1, 8000), $out, $len))
        ->toThrow(ValueError::class);
});
