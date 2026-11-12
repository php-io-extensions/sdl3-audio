<?php

declare(strict_types=1);

beforeEach(fn () => expect(SDL_Init(SDL_INIT_AUDIO))->toBeTrue());
afterEach(fn () => SDL_Quit());

/** Runs PHP code (so the VM reaches interrupt points) for $seconds. */
function spin(float $seconds): void
{
    $end = microtime(true) + $seconds;
    while (microtime(true) < $end) {
    }
}

it('serves a get callback on this thread, which puts on its own stream', function () {
    $calls = 0;
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000),
        function (SDL_AudioStream $s, int $additional, int $total) use (&$calls, &$stream) {
            $calls++;
            expect($s)->toBe($stream)
                ->and(SDL_PutAudioStreamData($s, str_repeat("\0", $additional), $additional))->toBeTrue();
        });
    SDL_ResumeAudioStreamDevice($stream);
    spin(0.5);

    expect($calls)->toBeGreaterThan(1);
});

it('calls a get callback inline when PHP itself reads the stream', function () {
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));
    SDL_SetAudioStreamGetCallback($stream, function (SDL_AudioStream $s, int $additional) {
        SDL_PutAudioStreamData($s, str_repeat('a', $additional), $additional);
    });

    expect(SDL_GetAudioStreamData($stream, $buf, 4))->toBe(4)
        ->and($buf)->toBe('aaaa');
});

it('calls a put callback inline when PHP puts', function () {
    $seen = [];
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));
    SDL_SetAudioStreamPutCallback($stream, function (SDL_AudioStream $s, int $additional, int $total) use (&$seen) {
        $seen[] = [$additional, $total];
    });

    SDL_PutAudioStreamData($stream, 'abcdef', 6);

    expect($seen)->toBe([[6, 6]]);
});

it('stops calling once the callback is cleared', function () {
    $calls = 0;
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));
    SDL_SetAudioStreamPutCallback($stream, function () use (&$calls) { $calls++; });
    SDL_PutAudioStreamData($stream, 'a', 1);

    expect(SDL_SetAudioStreamPutCallback($stream, null))->toBeTrue();
    SDL_PutAudioStreamData($stream, 'a', 1);

    expect($calls)->toBe(1);
});

it('lets a served callback clear itself', function () {
    $calls = 0;
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000),
        function (SDL_AudioStream $s) use (&$calls) {
            $calls++;
            SDL_SetAudioStreamGetCallback($s, null);
        });
    SDL_ResumeAudioStreamDevice($stream);
    spin(0.5);

    expect($calls)->toBe(1);
});

it('withdraws at the deadline when this thread sleeps', function () {
    $calls = 0;
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000),
        function () use (&$calls) { $calls++; });
    SDL_ResumeAudioStreamDevice($stream);
    $start = microtime(true);
    usleep(400_000);

    expect(microtime(true) - $start)->toBeLessThan(1.0)
        ->and($calls)->toBeLessThanOrEqual(1);
});

it('lets the exception a callback throws surface on this thread', function () {
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000),
        function () { throw new RuntimeException('from the callback'); });

    // Resumed inside the expectation: the callback can be served at the very next interrupt point.
    expect(function () use ($stream) {
        SDL_ResumeAudioStreamDevice($stream);
        spin(0.5);
    })->toThrow(RuntimeException::class, 'from the callback');
});

it('hands the postmix callback the mixed float buffer and takes back a same-length string', function () {
    $lengths = [];
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);
    expect(SDL_SetAudioPostmixCallback($device, function (SDL_AudioSpec $spec, string &$buffer, int $buflen) use (&$lengths) {
        $lengths[] = [$buflen, strlen($buffer), $spec->format];
        $buffer = str_repeat("\0", $buflen);
    }))->toBeTrue();
    spin(0.5);

    expect($lengths)->not->toBeEmpty()
        ->and($lengths[0][0])->toBe($lengths[0][1])
        ->and($lengths[0][2])->toBe(SDL_AUDIO_F32);
    SDL_CloseAudioDevice($device);
});

it('leaves the postmix buffer as SDL gave it when the closure leaves another length', function () {
    $calls = 0;
    $device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);
    SDL_SetAudioPostmixCallback($device, function (SDL_AudioSpec $spec, string &$buffer) use (&$calls) {
        $calls++;
        $buffer = 'x';
    });
    spin(0.5);

    expect($calls)->toBeGreaterThan(1);
    SDL_CloseAudioDevice($device);
});

it('releases streams and callback values on SDL_QuitSubSystem', function () {
    $held = new stdClass();
    $ref = WeakReference::create($held);
    $stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec(SDL_AUDIO_S16, 1, 8000),
        function () use ($held) {});
    SDL_ResumeAudioStreamDevice($stream);
    unset($held);
    spin(0.1);

    SDL_QuitSubSystem(SDL_INIT_AUDIO);

    expect($stream->pointer())->toBe(0)
        ->and($ref->get())->toBeNull();
});

it('calls the completion callback once SDL is done with a no-copy buffer', function () {
    $done = [];
    $stream = SDL_CreateAudioStream(spec(SDL_AUDIO_U8, 1, 8000), spec(SDL_AUDIO_U8, 1, 8000));

    expect(SDL_PutAudioStreamDataNoCopy($stream, 'abcd', 4, function (string $buf, int $buflen) use (&$done) {
        $done[] = [$buf, $buflen];
    }))->toBeTrue()
        ->and(SDL_GetAudioStreamData($stream, $out, 4))->toBe(4)
        ->and($out)->toBe('abcd');
    SDL_ClearAudioStream($stream);
    spin(0.05);

    expect($done)->toBe([['abcd', 4]]);
})->skip(fn () => ! function_exists('SDL_PutAudioStreamDataNoCopy'), 'SDL < 3.4');
