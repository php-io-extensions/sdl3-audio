---
type: Module
title: Callbacks
description: How SDL's audio-thread callbacks reach PHP callables on the thread that set them, the deadlines, forwarding SDL calls to the waiting audio thread, request end, quit and fork.
resource: src/callbacks.c
tags: [sdl3-audio, threads, callbacks]
status: draft
generated: { by: claude-opus/5.5, at: 2026-11-11T00:00:00Z }
sources:
  - id: callbacks
    resource: src/callbacks.c
    title: records, trampolines, serve, forwarding, lifecycle
  - id: tests
    resource: tests/CallbackTest.php
    title: CallbackTest, LifecycleTest
---

# Records

One per callback set: kind (get, put, postmix), stream or device id, the callable, the owner thread and its `&EG(vm_interrupt)`. SDL holds the record as `userdata`. SDL calls a get/put callback under the stream's lock and a postmix callback under the device's lock, and sets them under the same lock, so after a set call returns the old record is never called again and is freed (or, if its own closure replaced it, freed when that closure returns). Base: sokol-audio's `src/callbacks.c`.[^callbacks]

# A request

The trampoline, on SDL's thread: on the owner thread itself (PHP called `SDL_GetAudioStreamData` / `SDL_PutAudioStreamData`) it runs the closure inline. Otherwise it posts the request, raises the owner's `vm_interrupt` and waits until the audio asked about would have played: `additional_amount` bytes of the stream's input format (get/put) or `buflen` bytes of float32 (postmix), 5 ms to 1 s. Not started by then: withdrawn, and SDL goes on with what it has (a postmix buffer stays as SDL mixed it). The owner serves it from a chained `zend_interrupt_function`. A closure that throws leaves the exception at the interrupt point; no further request is served while it is pending.

Closures: get/put `(SDL_AudioStream $stream, int $additional_amount, int $total_amount)`; postmix `(SDL_AudioSpec $spec, string &$buffer, int $buflen)`, written back only when `$buffer` is still a string of `$buflen` bytes; no-copy completion `(string $buf, int $buflen)`.

# Forwarding

While the owner serves a request, SDL's thread waits holding the stream's (and for bound streams, the device's) lock. Every binding call that takes a stream or a device goes through `sdl3_audio_call()`: outside a callback it calls SDL; inside one it hands the call to the waiting audio thread, which runs it (SDL's mutexes are recursive) and returns the result. `sdl3_audio_exec()` is the one switch over the calls. Do not destroy a stream inside its own callback: SDL forbids it.[^callbacks]

# No-copy data (SDL 3.4)

The bytes are copied once into `malloc`'d memory that SDL reads; SDL's completion frees it on whatever thread calls it, after request end too. With a callable the completion is posted to the owner, which calls it with the bytes.

# Request end, quit, fork

RSHUTDOWN: the thread's records are marked dead (waiting requests withdraw), SDL's callbacks are set to NULL, the callables are released; no-copy data SDL still holds is freed by its completion. Quit (ext-sdl3's hooks): before, every waiting request withdraws; after, the thread's records are dropped. Fork: the child's records are dead and RSHUTDOWN makes no SDL calls there (SDL's threads and locks are the parent's). `LifecycleTest` covers request end and a forked child; `CallbackTest` the rest.[^tests]

[^callbacks]: callbacks
[^tests]: tests
