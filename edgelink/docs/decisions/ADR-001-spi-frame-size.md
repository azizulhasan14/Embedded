# ADR-001: Fixed 64-Byte SPI Frame Size

**Status**: Accepted
**Date**: 2026-12-15
**Deciders**: Project Team
**References**: Protocol Specification, SPI Design Baseline

## Context

The EdgeLink protocol requires a reliable communication channel between the STM32F446RE microcontroller and the Raspberry Pi 4 host. The SPI bus transfer size needs to be defined early to enable proper DMA buffer configuration and simplify frame parsing.

Options considered:

1. Variable-length frames with length prefix
2. Fixed 64-byte frames (chosen)
3. Fixed 32-byte frames
4. Fixed 128-byte frames

## Decision

We will use **fixed 64-byte frames** for all SPI transfers in Version 1.

## Rationale

1. **Predictable DMA Configuration**: Fixed-size buffers simplify SPI DMA setup on the STM32. The STM32F446 supports SPI slave mode with DMA on SPI2.
2. **Alignment with Protocol Header**: The frame header (magic, version, type, sequence, length, flags) fits comfortably within 64 bytes, leaving 48 bytes for payload.
3. **Performance Considerations**: 64 bytes is not arbitrary—it's a power of 2 that aligns with common SPI FIFO sizes and cache line boundaries on both platforms.
4. **Simplicity**: A single buffer size eliminates dynamic allocation complexity on the MCU and simplifies error handling.
5. **Validation**: 64 bytes is large enough to carry meaningful sensor telemetry or command responses while small enough to allow rapid polling.
6. **SPI Controller Support**: Both the Raspberry Pi SPI controller and STM32 SPI peripheral support 64-byte transfers without fragmentation.

## Consequences

### Positive

- Simplified buffer management on both MCU and Pi
- Predictable timing for real-time operations
- Easy to test and validate with known-good capture
- DMA-friendly size

### Negative

- Small payloads (e.g., ACK for simple commands) waste 62 bytes of bandwidth
- Cannot efficiently transmit larger telemetry payloads without multiple frames

### Mitigations for future

- Bandwidth optimization can be addressed in Version 2 if needed
- For telemetry, the unused bytes can carry timestamp padding or be used for future extensions

## Alternatives Considered

### Variable-length frames

- Would require length-first transfer or variable buffer sizing
- Complicates DMA configuration
- Not chosen to keep Version 1 scope minimal

### 128-byte frames

- Would waste more bandwidth for small messages
- Increases memory footprint
- No compelling benefit for Version 1 use case

### 32-byte frames

- Would limit telemetry payload to 16 bytes
- Insufficient for environmental telemetry (temperature, humidity, pressure = 12 bytes payload, leaving minimal room for error)

## Related Decisions

- ADR-002: SPI Mode 0 (CPOL=0, CPHA=0) selected for compatibility
- ADR-003: Little-endian byte order for protocol fields
- ADR-005: CRC-16/CCITT-FALSE for frame integrity
