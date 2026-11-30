# Tasks

## 1. Source Contract

- [x] 1.1 Add a raw IQ source interface and chunk type that expose open, read, and close lifecycle operations; verify with focused interface or test-double compilation.
- [x] 1.2 Define source chunk fields for valid byte length and end-of-stream; verify unit tests cover full, partial, and end-of-stream chunks.

## 2. Source Implementations

- [x] 2.1 Implement the file source and preserve `BUFFER_OVERLAP` between consecutive chunks; verify replay tests cover complete chunks, partial final chunks, and repeated EOF reads.
- [x] 2.2 Adapt the RTL-SDR callback and device lifecycle behind the source interface; verify hardware-independent tests cover callback chunk delivery and closing behavior.
- [x] 2.3 Report open failures without starting demodulation; verify the file-open failure path exits cleanly and logs an error.

## 3. Pipeline Integration

- [x] 3.1 Update `main()` to construct the file or RTL-SDR source from existing command-line options and remove direct source selection in ingest threads; verify `-r` replay and live-source build paths select the intended implementation.
- [x] 3.2 Update the demodulation loop to consume normalized source chunks instead of `SharedBuffer`; verify existing demodulation tests and raw replay behavior remain unchanged.
- [x] 3.3 Remove direct overlap copying from `main()` once source implementations own chunk assembly; verify overlap continuity with a replay fixture.

## 4. Verification

- [x] 4.1 Add focused source interface and file source tests to the existing test runner; verify `build-new/test_runner` passes.
- [x] 4.2 Build the complete backend; verify `build-new/ads-boost` and `build-new/test_runner` are produced.
- [x] 4.3 Run a raw IQ replay smoke test; verify the source emits no chunks after end-of-stream and demodulation completes successfully.
