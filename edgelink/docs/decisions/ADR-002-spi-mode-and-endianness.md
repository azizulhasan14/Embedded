# ADR-002: SPI Mode 0 and Little-Endian Byte Order

**Status**: Accepted  
**Date**: 2026-12-15  
**Deciders**: Project Team  
**References**: Protocol Specification, SPI Design Baseline

## Context

The SPI bus between Raspberry Pi 4 and STM32F446RE requires definition of:
1. SPI mode (CPOL/CPHA)
2. Byte order for multi-byte fields

## Decision

1. **SPI Mode**: Mode 0 (CPOL=0, CPHA=0)
2. **Byte Order**: Little-endian for all multi-byte protocol fields

## Rationale for SPI Mode 0

1. **Pi Default**: Raspberry Pi SPI0 defaults to Mode 0, matching hardware expectation without additional configuration.

2. **STM32 Support**: STM32F446 SPI peripheral fully supports slave mode in Mode 0.

3. **Common Convention**: Mode 0 is the most widely used SPI mode, making debugging easier with standard logic analyzers.

4. **Signal Integrity**: CPOL=0 means clock is low when idle, which typically provides better power-on behavior and allows pull-down resistors if needed.

## Rationale for Little-Endian

1. **Pi Native**: Raspberry Pi 4 ARM Cortex-A72 is little-endian, so the host can use native byte operations without conversion for most fields.

2. **STM32 Little-Endian**: STM32F446 is also little-endian (ARM Cortex-M4), so no byte swapping needed at MCU level either.

3. **Protocol Simplicity**: With both platforms being little-endian, the protocol can avoid explicit endianness conversion in most cases.

4. **Consistency with CRC**: CRC-16/CCITT-FALSE is defined in the project specification with little-endian storage.

5. **Network Protocols**: While network protocols often use big-endian, this is an embedded point-to-point protocol where little-endian is more natural.

## Implementation Notes

```c
// Little-endian encoding/decoding (protocol.h)
static inline uint16_t encode_u16_le(const uint8_t *buf) {
    return (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
}

static inline void decode_u16_le(uint16_t val, uint8_t *buf) {
    buf[0] = val & 0xFF;
    buf[1] = (val >> 8) & 0xFF;
}
```

## Consequences

### Positive
- No byte swapping needed on either platform
- Simpler implementation with fewer error modes
- Faster processing

### Negative
- None significant for this use case

## Verification

Both platforms were verified during bring-up to:
1. Configure SPI in Mode 0
2. Send and receive 64-byte frames
3. Confirm little-endian field interpretation

## Related Decisions

- ADR-001: 64-byte frame size (complements endianness choice)
- ADR-004: CRC-16 algorithm selection
- ADR-006: Protocol versioning strategy