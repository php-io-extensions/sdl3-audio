---
type: Reference
title: Bindings
description: Every function of SDL_audio.h by group, the translations, and the SDL 3.4-only surface.
resource: stubs/SDL_audio.stub.php
tags: [sdl3-audio, api]
status: draft
generated: { by: claude-opus/5.5, at: 2026-11-11T00:00:00Z }
sources:
  - id: stub
    resource: stubs/SDL_audio.stub.php
    title: the declaration
  - id: support
    resource: scripts/support.php
    title: header against bound functions, SUPPORT.md
---

# Coverage

`scripts/support.php` reads the installed `SDL_audio.h`, keeps the functions whose `\since` is at or below the running SDL, and checks each is a PHP function; it writes `SUPPORT.md`. 58 / 58 on SDL 3.4.20, 56 / 56 on 3.2.10.[^support]

# Groups

| Group | Functions |
|---|---|
| Formats | `SDL_GetAudioFormatName`, `SDL_GetSilenceValueForFormat`; the macros `SDL_DEFINE_AUDIO_FORMAT`, `SDL_AUDIO_BITSIZE`, `…BYTESIZE`, `…ISFLOAT`, `…ISBIGENDIAN`, `…ISLITTLEENDIAN`, `…ISSIGNED`, `…ISINT`, `…ISUNSIGNED`, `SDL_AUDIO_FRAMESIZE` as functions |
| Backends | `SDL_GetNumAudioDrivers`, `SDL_GetAudioDriver`, `SDL_GetCurrentAudioDriver` |
| Devices | `SDL_GetAudioPlaybackDevices`, `SDL_GetAudioRecordingDevices`, `SDL_GetAudioDeviceName`, `SDL_GetAudioDeviceFormat`, `SDL_GetAudioDeviceChannelMap`, `SDL_OpenAudioDevice`, `SDL_IsAudioDevicePhysical`, `SDL_IsAudioDevicePlayback`, `SDL_Pause/Resume/CloseAudioDevice`, `SDL_AudioDevicePaused`, `SDL_Get/SetAudioDeviceGain`, `SDL_SetAudioPostmixCallback` |
| Binding | `SDL_BindAudioStream(s)`, `SDL_UnbindAudioStream(s)`, `SDL_GetAudioStreamDevice`, `SDL_Pause/ResumeAudioStreamDevice`, `SDL_AudioStreamDevicePaused`, `SDL_OpenAudioDeviceStream` |
| Streams | `SDL_CreateAudioStream`, `SDL_DestroyAudioStream`, `SDL_GetAudioStreamProperties`, `SDL_Get/SetAudioStreamFormat`, `…FrequencyRatio`, `…Gain`, `…Input/OutputChannelMap`, `SDL_PutAudioStreamData`, `SDL_GetAudioStreamData`, `…Available`, `…Queued`, `SDL_Flush/ClearAudioStream`, `SDL_Lock/UnlockAudioStream`, `SDL_SetAudioStreamGet/PutCallback` |
| WAV, mixing | `SDL_LoadWAV`, `SDL_LoadWAV_IO` (ext-sdl3's `SDL_IOStream`; `closeio` releases it), `SDL_MixAudio`, `SDL_ConvertAudioSamples` |
| SDL 3.4 only | `SDL_PutAudioStreamDataNoCopy`, `SDL_PutAudioStreamPlanarData`, `SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN` |

# Translations

ext-sdl3's: a list's C count stays its own parameter (`sdl3_list_count` refuses a count past the list); bytes in are a `string` plus their C length (site `sdl3-audio-length` refuses a length past the string); bytes out are by-reference strings of exactly the bytes SDL wrote; SDL-allocated buffers (WAV, conversion, device lists, channel maps) are copied and `SDL_free`d; out-parameters are by reference; `SDL_AudioSpec` is a struct class, filled in place by the getters. Callbacks take a callable; `void *userdata` is dropped.[^stub]

Planar data: one `?string` per channel; each string must hold `num_samples` samples of the stream's input format.

# SDL behaviour passed through

* SDL 3.2's `SDL_ChannelMapDup` copies from NULL: the three channel-map getters SIGSEGV when no map is set (fixed in 3.4.0).
* `SDL_SetAudioStream{Input,Output}ChannelMap($s, null, $n)` needs `$n` to be the channel count.
* `SDL_IsAudioDevicePhysical(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK)` is true.
* `SDL_GetAudioDeviceChannelMap` sets `$count` to the channel count when it answers `null`.

[^stub]: stub
[^support]: support
