<?php

/** @generate-class-entries */

/**
 * An address other than 0 is trusted. SDL_DestroyAudioStream() releases it, and so does
 * SDL_QuitSubSystem(SDL_INIT_AUDIO) or SDL_Quit(), which destroy every stream.
 *
 * @not-serializable
 */
final class SDL_AudioStream
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): ?static {}
}

/** @not-serializable */
final class SDL_AudioSpec
{
    public int $format = 0;

    public int $channels = 0;

    public int $freq = 0;

    public function __construct(int $format = 0, int $channels = 0, int $freq = 0) {}
}

/**
 * @var int
 * @cvalue SDL_AUDIO_MASK_BITSIZE
 */
const SDL_AUDIO_MASK_BITSIZE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_MASK_FLOAT
 */
const SDL_AUDIO_MASK_FLOAT = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_MASK_BIG_ENDIAN
 */
const SDL_AUDIO_MASK_BIG_ENDIAN = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_MASK_SIGNED
 */
const SDL_AUDIO_MASK_SIGNED = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_UNKNOWN
 */
const SDL_AUDIO_UNKNOWN = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_U8
 */
const SDL_AUDIO_U8 = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S8
 */
const SDL_AUDIO_S8 = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S16LE
 */
const SDL_AUDIO_S16LE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S16BE
 */
const SDL_AUDIO_S16BE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S32LE
 */
const SDL_AUDIO_S32LE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S32BE
 */
const SDL_AUDIO_S32BE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_F32LE
 */
const SDL_AUDIO_F32LE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_F32BE
 */
const SDL_AUDIO_F32BE = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S16
 */
const SDL_AUDIO_S16 = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_S32
 */
const SDL_AUDIO_S32 = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_F32
 */
const SDL_AUDIO_F32 = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK
 */
const SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK = UNKNOWN;

/**
 * @var int
 * @cvalue SDL_AUDIO_DEVICE_DEFAULT_RECORDING
 */
const SDL_AUDIO_DEVICE_DEFAULT_RECORDING = UNKNOWN;

#if SDL_VERSION_ATLEAST(3, 4, 0)
/**
 * @var string
 * @cvalue SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN
 */
const SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN = UNKNOWN;
#endif

function SDL_DEFINE_AUDIO_FORMAT(int $signed, int $bigendian, int $flt, int $size): int {}

function SDL_AUDIO_BITSIZE(int $x): int {}

function SDL_AUDIO_BYTESIZE(int $x): int {}

function SDL_AUDIO_ISFLOAT(int $x): int {}

function SDL_AUDIO_ISBIGENDIAN(int $x): int {}

function SDL_AUDIO_ISLITTLEENDIAN(int $x): int {}

function SDL_AUDIO_ISSIGNED(int $x): int {}

function SDL_AUDIO_ISINT(int $x): int {}

function SDL_AUDIO_ISUNSIGNED(int $x): int {}

function SDL_AUDIO_FRAMESIZE(SDL_AudioSpec $x): int {}

function SDL_GetNumAudioDrivers(): int {}

function SDL_GetAudioDriver(int $index): ?string {}

function SDL_GetCurrentAudioDriver(): ?string {}

function SDL_GetAudioPlaybackDevices(?int &$count): ?array {}

function SDL_GetAudioRecordingDevices(?int &$count): ?array {}

function SDL_GetAudioDeviceName(int $devid): ?string {}

function SDL_GetAudioDeviceFormat(int $devid, SDL_AudioSpec $spec, ?int &$sample_frames): bool {}

function SDL_GetAudioDeviceChannelMap(int $devid, ?int &$count): ?array {}

function SDL_CreateAudioStream(?SDL_AudioSpec $src_spec, ?SDL_AudioSpec $dst_spec): ?SDL_AudioStream {}

function SDL_GetAudioStreamProperties(SDL_AudioStream $stream): int {}

function SDL_GetAudioStreamFormat(SDL_AudioStream $stream, ?SDL_AudioSpec $src_spec, ?SDL_AudioSpec $dst_spec): bool {}

function SDL_SetAudioStreamFormat(SDL_AudioStream $stream, ?SDL_AudioSpec $src_spec, ?SDL_AudioSpec $dst_spec): bool {}

function SDL_GetAudioStreamFrequencyRatio(SDL_AudioStream $stream): float {}

function SDL_SetAudioStreamFrequencyRatio(SDL_AudioStream $stream, float $ratio): bool {}

function SDL_GetAudioStreamGain(SDL_AudioStream $stream): float {}

function SDL_SetAudioStreamGain(SDL_AudioStream $stream, float $gain): bool {}

function SDL_GetAudioStreamInputChannelMap(SDL_AudioStream $stream, ?int &$count): ?array {}

function SDL_GetAudioStreamOutputChannelMap(SDL_AudioStream $stream, ?int &$count): ?array {}

function SDL_SetAudioStreamInputChannelMap(SDL_AudioStream $stream, ?array $chmap, int $count): bool {}

function SDL_SetAudioStreamOutputChannelMap(SDL_AudioStream $stream, ?array $chmap, int $count): bool {}

function SDL_PutAudioStreamData(SDL_AudioStream $stream, string $buf, int $len): bool {}

#if SDL_VERSION_ATLEAST(3, 4, 0)
/**
 * SDL reads a copy of $buf without copying it again. $callback runs on this thread once SDL is
 * done with the data.
 */
function SDL_PutAudioStreamDataNoCopy(SDL_AudioStream $stream, string $buf, int $len, ?callable $callback): bool {}

function SDL_PutAudioStreamPlanarData(SDL_AudioStream $stream, ?array $channel_buffers, int $num_channels, int $num_samples): bool {}
#endif

function SDL_GetAudioStreamData(SDL_AudioStream $stream, ?string &$buf, int $len): int {}

function SDL_GetAudioStreamAvailable(SDL_AudioStream $stream): int {}

function SDL_GetAudioStreamQueued(SDL_AudioStream $stream): int {}

function SDL_FlushAudioStream(SDL_AudioStream $stream): bool {}

function SDL_ClearAudioStream(SDL_AudioStream $stream): bool {}

function SDL_LockAudioStream(SDL_AudioStream $stream): bool {}

function SDL_UnlockAudioStream(SDL_AudioStream $stream): bool {}

/**
 * $callback runs on this thread at its next VM interrupt point; SDL's audio thread waits for it as
 * long as the audio it asks about lasts, then goes on without it. SDL calls made inside it run on
 * that audio thread, which holds the stream's lock. Do not destroy the stream inside it (SDL's rule).
 */
function SDL_SetAudioStreamGetCallback(SDL_AudioStream $stream, ?callable $callback): bool {}

/** Served as SDL_SetAudioStreamGetCallback()'s callback is. */
function SDL_SetAudioStreamPutCallback(SDL_AudioStream $stream, ?callable $callback): bool {}

function SDL_DestroyAudioStream(SDL_AudioStream $stream): void {}

function SDL_OpenAudioDevice(int $devid, ?SDL_AudioSpec $spec): int {}

function SDL_PauseAudioDevice(int $devid): bool {}

function SDL_ResumeAudioDevice(int $devid): bool {}

function SDL_AudioDevicePaused(int $devid): bool {}

function SDL_GetAudioDeviceGain(int $devid): float {}

function SDL_SetAudioDeviceGain(int $devid, float $gain): bool {}

function SDL_CloseAudioDevice(int $devid): void {}

function SDL_BindAudioStreams(int $devid, ?array $streams, int $num_streams): bool {}

function SDL_BindAudioStream(int $devid, SDL_AudioStream $stream): bool {}

function SDL_UnbindAudioStreams(?array $streams, int $num_streams): void {}

function SDL_UnbindAudioStream(SDL_AudioStream $stream): void {}

function SDL_GetAudioStreamDevice(SDL_AudioStream $stream): int {}

function SDL_PauseAudioStreamDevice(SDL_AudioStream $stream): bool {}

function SDL_ResumeAudioStreamDevice(SDL_AudioStream $stream): bool {}

function SDL_AudioStreamDevicePaused(SDL_AudioStream $stream): bool {}

/** $callback is the stream's get callback on a playback device, its put callback on a recording one. */
function SDL_OpenAudioDeviceStream(int $devid, ?SDL_AudioSpec $spec, ?callable $callback): ?SDL_AudioStream {}

/**
 * $callback gets the mixed float32 bytes by reference; a string of the same length is written back,
 * anything else leaves the buffer as SDL mixed it. Served as SDL_SetAudioStreamGetCallback()'s is.
 */
function SDL_SetAudioPostmixCallback(int $devid, ?callable $callback): bool {}

/** closeio true releases the SDL_IOStream: SDL closes it, even when loading fails. */
function SDL_LoadWAV_IO(SDL_IOStream $src, bool $closeio, SDL_AudioSpec $spec, ?string &$audio_buf, ?int &$audio_len): bool {}

function SDL_LoadWAV(string $path, SDL_AudioSpec $spec, ?string &$audio_buf, ?int &$audio_len): bool {}

function SDL_MixAudio(string &$dst, string $src, int $format, int $len, float $volume): bool {}

function SDL_ConvertAudioSamples(SDL_AudioSpec $src_spec, string $src_data, int $src_len, SDL_AudioSpec $dst_spec, ?string &$dst_data, ?int &$dst_len): bool {}

function SDL_IsAudioDevicePhysical(int $devid): bool {}

function SDL_IsAudioDevicePlayback(int $devid): bool {}

function SDL_GetAudioFormatName(int $format): string {}

function SDL_GetSilenceValueForFormat(int $format): int {}
