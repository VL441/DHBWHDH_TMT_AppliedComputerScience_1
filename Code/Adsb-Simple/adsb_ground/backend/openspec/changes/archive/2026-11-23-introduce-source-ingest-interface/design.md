# Design

## Context

See `proposal.md` for the motivation. The current `main()` function selects between `ingest_from_file()` and `ingest_raw_iq_data()`, while both implementations manipulate `SharedBuffer` directly. RTL-SDR also uses an asynchronous callback, and overlap handling is duplicated across source and consumer code.

## Goals / Non-Goals

**Goals:**
- Decouple source selection and acquisition from demodulation.
- Preserve live RTL-SDR and raw IQ file behavior.
- Make source implementations independently testable.
- Keep chunk sizing and overlap compatible with `Demodulator`.

**Non-Goals:**
- Change demodulation algorithms or decoded ADS-B message behavior.
- Introduce a service, daemon, or remote ingestion protocol.
- Re-enable or redesign the WebSocket implementation.
- Add configuration formats beyond the existing command-line options.

## Decisions

### Use a synchronous pull interface

Define a source interface with lifecycle and read operations. A pull interface lets `main()` consume either hardware or replay consistently; the RTL-SDR implementation adapts its callback into an internal queue, while file replay uses direct reads.

Alternative: preserve RTL-SDR callbacks and expose a shared buffer interface. This was rejected because it keeps device-specific synchronization visible to the caller and makes source implementations harder to test.

### Return normalized raw sample chunks

The interface will return a chunk containing the raw bytes, the number of valid bytes, and end-of-stream state. The chunk representation will remain independent of RTL-SDR types and file streams.

Alternative: pass a fixed array reference as in `SharedBuffer`. This was rejected because ownership and partial final chunks would remain implicit.

### Keep overlap inside the source implementations

Each source will produce chunks in the format expected by `Demodulator`, including the existing overlap prefix. The demodulation loop will not copy overlap or know whether data came from hardware or a file.

Alternative: centralize overlap in `main()`. This was rejected because each implementation already knows how to fill the chunk and source selection should not dictate chunk assembly details.

### Replace `SharedBuffer` as the source contract

`SharedBuffer` will no longer be the interface between source implementations and `main()`. It may remain as an internal synchronization mechanism for the RTL-SDR adapter, but callers will receive chunks through the source interface.

### Keep source construction in `main()`

For this change, `main()` remains the composition root and chooses the file or RTL-SDR implementation from existing command-line flags. Later architectural changes may move composition elsewhere.

## Risks / Trade-offs

- **RTL-SDR callback queueing** → Requires bounded buffering and clear stopping behavior to avoid losing data or blocking shutdown.
- **Partial final file chunks** → The interface must distinguish valid bytes from padding and mark end-of-stream atomically.
- **Overlapping chunk changes** → Preserve `BUFFER_OVERLAP` and add replay tests that prove boundary continuity.
- **Existing callback timing** → A blocking read adapter must avoid data races while hardware callbacks continue.

## Migration Plan

1. Add the source interface and a normalized chunk type.
2. Add RTL-SDR and file implementations behind the interface.
3. Route `main()` through the interface while retaining existing command-line behavior.
4. Add focused tests for source selection and file chunk/end-of-stream behavior.
5. Run the existing test target and raw replay smoke test.
