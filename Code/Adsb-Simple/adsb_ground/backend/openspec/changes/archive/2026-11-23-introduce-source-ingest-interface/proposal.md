# Proposal

## Why

Raw IQ ingestion is currently split between device-specific RTL-SDR code, file replay code, and `main()`, making the sources difficult to test or replace independently. An explicit source abstraction will isolate acquisition behind a stable contract while preserving live SDR and recorded-file behavior.

## What Changes

- Add a raw sample source interface for opening, reading, and closing ingest sources.
- Add an RTL-SDR implementation of the interface.
- Add a raw IQ file implementation of the interface.
- Move source overlap handling and source-specific synchronization into the implementations.
- Update `main()` to construct a source from the command-line mode and consume normalized chunks.

## Capabilities

### New Capabilities
- `source-ingestion`: Provides a source-independent contract for live and replayed raw IQ ingestion.

### Modified Capabilities
- None.

## Impact

- Affected code: `src/sdr_handler.h`, `src/sdr_handler.cpp`, `src/ads-boost.cpp`, and the source-ingestion test coverage.
- New abstraction: a raw sample source interface and source implementations.
- Existing `-r` raw IQ replay, live RTL-SDR ingest, demodulation input, and output buffering behavior remain in scope for compatibility.
