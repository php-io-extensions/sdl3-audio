<?php

declare(strict_types=1);

if (! extension_loaded('sdl3')) {
    throw new RuntimeException('The sdl3 extension is not loaded; install ext-sdl3 first');
}

/** macOS signal numbers a kept refusal's probe dies by; Linux SIGSEGV is 11 too. */
const PROBE_SIGBUS = 10;
const PROBE_SIGSEGV = 11;

/** Skips a tests/Probes test unless the loaded ext-sdl3-audio is a probe build (--enable-sdl3-audio-probes). */
function requireProbeBuild(): void
{
    if (! defined('SDL3_AUDIO_PROBES')) {
        test()->markTestSkipped('ext-sdl3-audio is not a probe build (configure --enable-sdl3-audio-probes): SDL3_AUDIO_PROBES is undefined');
    }
}

/**
 * Runs $code in a child of this PHP with only ext-sdl3 and ext-sdl3-audio loaded and SDL_INIT_AUDIO
 * up on SDL's dummy output. $siteOff names the kept site SDL3_AUDIO_PROBE_OFF turns off, null keeps
 * every site. $gmalloc runs the child under libgmalloc with Zend's allocator off, so a native
 * over-read of PHP memory faults at the guard page.
 *
 * @return array{signal: ?int, stdout: string}
 */
function sdl3AudioProbe(string $code, ?string $siteOff, bool $gmalloc = false): array
{
    $script = "<?php\ndeclare(strict_types=1);\nSDL_Init(SDL_INIT_AUDIO);\ntry {\n".$code."\n} catch (Throwable \$t) {\n    echo 'REFUSED ', get_class(\$t), ': ', \$t->getMessage(), \"\\n\";\n}\necho \"SURVIVED\\n\";\n";
    $file = tempnam(sys_get_temp_dir(), 'sdl3-audio-probe');
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['SDL3_AUDIO_PROBE_OFF'], $env['DYLD_INSERT_LIBRARIES'], $env['USE_ZEND_ALLOC']);
    $env['XDEBUG_MODE'] = 'off';
    $env['SDL_AUDIO_DRIVER'] = 'dummy';
    if ($siteOff !== null) {
        $env['SDL3_AUDIO_PROBE_OFF'] = $siteOff;
    }
    if ($gmalloc) {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }

    $dir = ini_get('extension_dir');
    $command = [PHP_BINARY, '-n', '-d', 'memory_limit=128M', '-d', "extension=$dir/sdl3.so", '-d', "extension=$dir/sdl3_audio.so", $file];
    $process = proc_open($command, [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['file', '/dev/null', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    fclose($pipes[1]);
    do {
        $status = proc_get_status($process);
        if ($status['running']) {
            usleep(20_000);
        }
    } while ($status['running']);
    proc_close($process);
    @unlink($file);

    return ['signal' => $status['signaled'] ? $status['termsig'] : null, 'stdout' => $stdout];
}

function spec(int $format, int $channels, int $freq): SDL_AudioSpec
{
    return new SDL_AudioSpec($format, $channels, $freq);
}
