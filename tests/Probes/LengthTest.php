<?php

declare(strict_types=1);

// Site sdl3-audio-length (outcome 1): SDL reads the byte count the caller gives from the string.
// A count past the string makes it read past the end of PHP's memory. The child runs under
// libgmalloc, so the over-read faults at the guard page.

beforeEach(fn () => requireProbeBuild());

it('refuses a put length past the string, which SDL copies past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $spec = new SDL_AudioSpec(SDL_AUDIO_U8, 1, 8000);
        $stream = SDL_CreateAudioStream($spec, $spec);
        SDL_PutAudioStreamData($stream, 'ab', 1 << 20);
    PHP;

    $kept = sdl3AudioProbe($code, null, gmalloc: true);
    $off = sdl3AudioProbe($code, 'sdl3-audio-length', gmalloc: true);

    expect($kept['signal'])->toBeNull()
        ->and($kept['stdout'])->toContain('REFUSED ValueError: SDL_PutAudioStreamData(): Argument #3 ($len) must be between 0 and the length of argument #2 ($buf)')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('refuses a mix length past either string, which SDL reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $dst = 'ab';
        SDL_MixAudio($dst, 'ab', SDL_AUDIO_U8, 1 << 20, 1.0);
    PHP;

    $kept = sdl3AudioProbe($code, null, gmalloc: true);
    $off = sdl3AudioProbe($code, 'sdl3-audio-length', gmalloc: true);

    expect($kept['signal'])->toBeNull()
        ->and($kept['stdout'])->toContain('REFUSED ValueError: SDL_MixAudio(): Argument #4 ($len) must be between 0 and the length of arguments #1 ($dst) and #2 ($src)')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('refuses a planar channel shorter than num_samples, which SDL reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $spec = new SDL_AudioSpec(SDL_AUDIO_U8, 2, 8000);
        $stream = SDL_CreateAudioStream($spec, $spec);
        SDL_PutAudioStreamPlanarData($stream, ['ab', 'cd'], 2, 1 << 20);
    PHP;

    $kept = sdl3AudioProbe($code, null, gmalloc: true);
    $off = sdl3AudioProbe($code, 'sdl3-audio-length', gmalloc: true);

    expect($kept['signal'])->toBeNull()
        ->and($kept['stdout'])->toContain('REFUSED ValueError: SDL_PutAudioStreamPlanarData(): Argument #4 ($num_samples) must be between 0 and the length of every string in argument #2 ($channel_buffers)')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
})->skip(fn () => ! function_exists('SDL_PutAudioStreamPlanarData'), 'SDL < 3.4');
