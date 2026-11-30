# source-ingestion Specification

## Purpose

Defines source-independent behavior for supplying raw IQ samples to the ADS-B demodulation pipeline from live hardware or replayable recordings.

## Requirements

### Requirement: Raw source lifecycle
The system SHALL expose raw IQ ingestion through a source-independent lifecycle that can open, read, and close a source.

#### Scenario: Successful source setup
- **WHEN** a raw source is selected
- **THEN** the system opens that source before requesting IQ data

#### Scenario: Source setup failure
- **WHEN** a source cannot be opened
- **THEN** the system reports the failure and does not start demodulation for that source

#### Scenario: Source shutdown
- **WHEN** ingestion stops
- **THEN** the system closes the selected source

### Requirement: Raw sample chunk delivery
The system SHALL deliver raw IQ samples to the demodulation pipeline as bounded chunks with explicit end-of-stream and available-length metadata.

#### Scenario: Live RTL-SDR data
- **WHEN** the RTL-SDR source receives hardware samples
- **THEN** it delivers those samples as raw IQ chunks without exposing RTL-SDR callbacks to the main processing loop

#### Scenario: Raw file replay
- **WHEN** the raw IQ file source reaches a complete chunk
- **THEN** it delivers the chunk and preserves the configured overlap between consecutive chunks

#### Scenario: Partial final chunk
- **WHEN** a raw IQ file ends before a full chunk
- **THEN** the system delivers the available bytes once, marks end-of-stream, and stops subsequent reads

### Requirement: Source selection
The system SHALL select exactly one raw source for a run based on command-line input.

#### Scenario: Raw file input
- **WHEN** a raw IQ input file is specified
- **THEN** the system uses the file source instead of initializing RTL-SDR hardware

#### Scenario: Live hardware input
- **WHEN** no raw IQ file is specified and no demodulated replay is selected
- **THEN** the system uses the RTL-SDR source
