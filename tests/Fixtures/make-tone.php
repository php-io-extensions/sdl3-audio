<?php

declare(strict_types=1);

// Writes tone.wav: 1 s of a 440 Hz sine, signed 16-bit little-endian mono at 8000 Hz (16000 data bytes).

$rate = 8000;
$samples = '';
for ($i = 0; $i < $rate; $i++) {
    $samples .= pack('v', (int) round(sin(2 * M_PI * 440 * $i / $rate) * 12000) & 0xFFFF);
}

$wav = 'RIFF'.pack('V', 36 + strlen($samples)).'WAVE'
    .'fmt '.pack('VvvVVvv', 16, 1, 1, $rate, $rate * 2, 2, 16)
    .'data'.pack('V', strlen($samples)).$samples;

file_put_contents(__DIR__.'/tone.wav', $wav);
