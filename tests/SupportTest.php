<?php

declare(strict_types=1);

it('binds every function of the SDL_audio.h it was built against, and SUPPORT.md says so', function () {
    exec(escapeshellarg(PHP_BINARY).' '.escapeshellarg(dirname(__DIR__).'/scripts/support.php').' --check 2>&1', $out, $code);

    expect($code)->toBe(0, implode("\n", $out));
});
