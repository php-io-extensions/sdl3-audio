<?php

declare(strict_types=1);

it('loads after sdl3 and declares the dependency', function () {
    expect(extension_loaded('sdl3_audio'))->toBeTrue()
        ->and((new ReflectionExtension('sdl3_audio'))->getDependencies())->toBe(['sdl3' => 'Required'])
        ->and(phpversion('sdl3_audio'))->toBe('0.11.0');
});

it('fails to load without sdl3, cleanly', function () {
    $ext = ini_get('extension_dir').'/sdl3_audio.so';
    expect(file_exists($ext))->toBeTrue();
    exec(escapeshellarg(PHP_BINARY).' -n -d extension='.escapeshellarg($ext).' -r "echo 1;" 2>&1', $out, $code);
    expect(implode("\n", $out))->toMatch('/required module "sdl3"|symbol not found|undefined symbol/')
        ->and($code)->toBeLessThan(128);
});
