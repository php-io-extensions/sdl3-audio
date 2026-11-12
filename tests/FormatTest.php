<?php

declare(strict_types=1);

it('binds the format values', function () {
    expect(SDL_AUDIO_UNKNOWN)->toBe(0x0000)
        ->and(SDL_AUDIO_U8)->toBe(0x0008)
        ->and(SDL_AUDIO_S8)->toBe(0x8008)
        ->and(SDL_AUDIO_S16LE)->toBe(0x8010)
        ->and(SDL_AUDIO_S16BE)->toBe(0x9010)
        ->and(SDL_AUDIO_S32LE)->toBe(0x8020)
        ->and(SDL_AUDIO_S32BE)->toBe(0x9020)
        ->and(SDL_AUDIO_F32LE)->toBe(0x8120)
        ->and(SDL_AUDIO_F32BE)->toBe(0x9120)
        ->and(SDL_AUDIO_F32)->toBe(pack('S', 1) === "\x01\x00" ? SDL_AUDIO_F32LE : SDL_AUDIO_F32BE)
        ->and(SDL_AUDIO_MASK_BITSIZE)->toBe(0xFF)
        ->and(SDL_AUDIO_MASK_FLOAT)->toBe(1 << 8)
        ->and(SDL_AUDIO_MASK_BIG_ENDIAN)->toBe(1 << 12)
        ->and(SDL_AUDIO_MASK_SIGNED)->toBe(1 << 15)
        ->and(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK)->toBe(0xFFFFFFFF)
        ->and(SDL_AUDIO_DEVICE_DEFAULT_RECORDING)->toBe(0xFFFFFFFE);
});

it('binds the SDL 3.4 stream property name', function () {
    expect(SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN)->toBe('SDL.audiostream.auto_cleanup');
})->skip(fn () => ! defined('SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN'), 'SDL < 3.4');

it('evaluates the format macros as SDL does', function () {
    expect(SDL_DEFINE_AUDIO_FORMAT(1, 0, 1, 32))->toBe(SDL_AUDIO_F32LE)
        ->and(SDL_AUDIO_BITSIZE(SDL_AUDIO_S16LE))->toBe(16)
        ->and(SDL_AUDIO_BYTESIZE(SDL_AUDIO_S16LE))->toBe(2)
        ->and(SDL_AUDIO_ISFLOAT(SDL_AUDIO_S16LE))->toBe(0)
        ->and(SDL_AUDIO_ISFLOAT(SDL_AUDIO_F32LE))->toBe(SDL_AUDIO_MASK_FLOAT)
        ->and(SDL_AUDIO_ISBIGENDIAN(SDL_AUDIO_S32BE))->toBe(SDL_AUDIO_MASK_BIG_ENDIAN)
        ->and(SDL_AUDIO_ISLITTLEENDIAN(SDL_AUDIO_S32BE))->toBe(0)
        ->and(SDL_AUDIO_ISSIGNED(SDL_AUDIO_U8))->toBe(0)
        ->and(SDL_AUDIO_ISINT(SDL_AUDIO_U8))->toBe(1)
        ->and(SDL_AUDIO_ISUNSIGNED(SDL_AUDIO_U8))->toBe(1)
        ->and(SDL_AUDIO_FRAMESIZE(new SDL_AudioSpec(SDL_AUDIO_F32, 2, 48000)))->toBe(8);
});

it('names formats and their silence', function () {
    expect(SDL_GetAudioFormatName(SDL_AUDIO_S16LE))->toBe('SDL_AUDIO_S16LE')
        ->and(SDL_GetAudioFormatName(0x1234))->toBe('SDL_AUDIO_UNKNOWN')
        ->and(SDL_GetSilenceValueForFormat(SDL_AUDIO_U8))->toBe(0x80)
        ->and(SDL_GetSilenceValueForFormat(SDL_AUDIO_S16))->toBe(0);
});

it('builds SDL_AudioSpec field by field, zero by default', function () {
    $zero = new SDL_AudioSpec();
    $spec = new SDL_AudioSpec(SDL_AUDIO_S16, 2, 44100);

    expect([$zero->format, $zero->channels, $zero->freq])->toBe([0, 0, 0])
        ->and([$spec->format, $spec->channels, $spec->freq])->toBe([SDL_AUDIO_S16, 2, 44100]);
});
