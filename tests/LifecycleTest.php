<?php

declare(strict_types=1);

/** Runs $code in a child PHP with sdl3 and sdl3_audio on SDL's dummy output; answers [exit code, seconds]. */
function runChild(string $code): array
{
    $file = tempnam(sys_get_temp_dir(), 'sdl3-audio-life');
    file_put_contents($file, "<?php\ndeclare(strict_types=1);\n".$code);
    $dir = ini_get('extension_dir');
    $env = getenv();
    $env['SDL_AUDIO_DRIVER'] = 'dummy';
    $start = microtime(true);
    $process = proc_open([PHP_BINARY, '-n', '-d', "extension=$dir/sdl3.so", '-d', "extension=$dir/sdl3_audio.so", $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['file', '/dev/null', 'w'], 2 => ['file', '/dev/null', 'w']], $pipes, null, $env);
    do {
        $status = proc_get_status($process);
        if ($status['running']) {
            if (microtime(true) - $start > 10) {
                proc_terminate($process, 9);
            }
            usleep(20_000);
        }
    } while ($status['running']);
    proc_close($process);
    @unlink($file);

    return [$status['signaled'] ? 128 + $status['termsig'] : $status['exitcode'], microtime(true) - $start];
}

it('ends a request whose callbacks are still live', function () {
    [$code, $seconds] = runChild(<<<'PHP'
        SDL_Init(SDL_INIT_AUDIO);
        $s = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, new SDL_AudioSpec(SDL_AUDIO_S16, 1, 8000), function () {});
        $d = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, null);
        SDL_SetAudioPostmixCallback($d, function () {});
        SDL_ResumeAudioStreamDevice($s);
        $end = microtime(true) + 0.2;
        while (microtime(true) < $end) {}
        PHP);

    expect($code)->toBe(0)->and($seconds)->toBeLessThan(5.0);
});

it('lets a forked child end cleanly while the parent keeps its callbacks', function () {
    [$code] = runChild(<<<'PHP'
        SDL_Init(SDL_INIT_AUDIO);
        $calls = 0;
        $s = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, new SDL_AudioSpec(SDL_AUDIO_S16, 1, 8000), function () use (&$calls) { $calls++; });
        SDL_ResumeAudioStreamDevice($s);
        $pid = pcntl_fork();
        if ($pid === 0) {
            exit(0);
        }
        pcntl_waitpid($pid, $status);
        $end = microtime(true) + 0.3;
        while (microtime(true) < $end) {}
        exit(pcntl_wexitstatus($status) === 0 && $calls > 0 ? 0 : 3);
        PHP);

    expect($code)->toBe(0);
})->skip(fn () => ! function_exists('pcntl_fork'), 'this PHP has no pcntl');
