# SPI Protocol Specification (Version 1)

## Overview

This document defines the wire protocol between the Raspberry Pi 4 (SPI controller/master) and the STM32F446RE (SPI peripheral/target/slave) for the EdgeLink platform.

## Roles

- **Raspberry Pi 4**: SPI0 controller/master, generates SCLK and chip select
- **STM32F446RE**: SPI2 peripheral/target/slave on PB12/PB13/PB14/PB15
- **DATA_READY**: GPIO signal from STM32 (PC7) to Pi (GPIO17) indicating staged response

## Transaction Model

**Pipelined Full-Duplex Exchange:**

1. STM32 prepares fixed-length response frame in TX shadow buffer (double-buffered against active DMA)
2. STM32 asserts DATA_READY (level-held)
3. Pi observes DATA_READY, initiates 64-byte SPI transfer
4. During transfer: Pi TX → STM32 RX, STM32 TX → Pi RX simultaneously
5. STM32 captures host request after transfer completes (verifying `NSS` boundary and clocked byte count)
6. STM32 processes request, prepares next response in inactive buffer
7. DATA_READY remains asserted while responses pending

This makes the one-exchange pipeline latency explicit. The host API must not pretend an immediate response is available when the wire protocol delivers it on a subsequent transaction.

## Frame Format

**Fixed size: 64 bytes**

All multi-byte fields use **little-endian** byte order. The parser must encode/decode fields explicitly; do not cast byte array to packed C struct.

| Offset | Size | Field | Description |
|--------|------|-------|-------------|
| 0 | 2 | `magic` | Constant bytes `0x45 0x4C` (`EL`) |
| 2 | 1 | `version` | Protocol major version; Version 1 = `0x01` |
| 3 | 1 | `message_type` | Request, response, telemetry, event, or error |
| 4 | 2 | `sequence` | Unsigned 16-bit sequence number, little-endian |
| 6 | 2 | `payload_length` | Number of payload bytes, little-endian; 0–48 |
| 8 | 1 | `flags` | Message flags; undefined bits must be zero |
| 9 | 1 | `reserved0` | Must be zero in Version 1 |
| 10 | 48 | `payload` | Message-specific payload; unused bytes zero-filled |
| 58 | 4 | `reserved1` | Must be zero in Version 1 |
| 62 | 2 | `crc16` | CRC-16 over bytes 0–61, stored little-endian |

> **Integrity vs. Authenticity Note (v1):** `crc16` detects accidental corruption and framing slip; it does **not** deduplicate identical replayed frames or authenticate the sender. A future v2 profile should bind a session/boot `epoch` and an authentication tag (HMAC/CMAC or AEAD) over the full header and payload.

## CRC Definition

**CRC-16/CCITT-FALSE**
- Width: 16 bits
- Polynomial: `0x1021`
- Initial value: `0xFFFF`
- Reflected input: false
- Reflected output: false
- Final XOR: `0x0000`
- Coverage: frame bytes 0 through 61 inclusive
- Storage: bytes 62–63, little-endian

**Test Vector:**
Input:  0x45 0x4C 0x01 0x01 0x00 0x01 0x00 0x00 0x00 ... (zeros to byte 61)
CRC:    0x8A 0x2F (little-endian: 0x2F 0x8A at bytes 62-63)

Implement the same test vectors in C and Python. CRC implementation must be independently unit-tested before hardware integration.

## Message Types

| Value | Name | Direction | Purpose |
|-------|------|-----------|---------|
| `0x01` | `HOST_NOP` | Host → Device | Host poll/no-op; allows device response/telemetry to be clocked out |
| `0x02` | `GET_STATUS` | Host → Device | Host requests current device status |
| `0x03` | `SET_CONFIG` | Host → Device | Host updates supported configuration fields |
| `0x04` | `GET_CONFIG` | Host → Device | Host requests current configuration |
| `0x05` | `ACK` | Device → Host | Device acknowledges a request |
| `0x06` | `NACK` | Device → Host | Device rejects a request with error code |
| `0x07` | `TELEMETRY` | Device → Host | Device sensor/status telemetry |
| `0x08` | `EVENT` | Device → Host | Device asynchronous event |
| `0x09` | `ERROR_STATUS` | Device → Host | Device error counters and status |
| `0x0A` | `PING` | Host → Device | Host liveness/round-trip check |
| `0x0B` | `PONG` | Device → Host | Device liveness response |

Values `0x0C`–`0xFF` reserved for future use.

## Message Payloads

### HOST_NOP (0x01)
- Payload length: 0
- No payload

### GET_STATUS (0x02)
- Payload length: 0
- No payload
- Response: ACK with status payload or TELEMETRY

### SET_CONFIG (0x03)
- Payload length: Variable (max 48)
- Payload structure:
  struct {
      uint16_t config_id;      // Configuration parameter ID
      uint16_t reserved;       // Must be 0
      uint8_t  value[44];      // Parameter value (format per config_id)
  }
- Response: ACK or NACK

### GET_CONFIG (0x04)
- Payload length: 2
- Payload: `uint16_t config_id`
- Response: ACK with config payload or NACK

### ACK (0x05)
- Payload length: Variable
- Payload: Command-specific response data
- Sequence matches request sequence

### NACK (0x06)
- Payload length: 2
- Payload: `uint16_t error_code`
- Sequence matches request sequence

### TELEMETRY (0x07)
- Payload length: Variable (max 48)
- Payload structure:
  struct {
      uint32_t timestamp_ms;   // Uptime in milliseconds
      uint16_t sensor_id;      // Sensor identifier
      uint16_t reserved;       // Must be 0
      int32_t  value[10];      // Sensor readings (format per sensor_id)
  }

### EVENT (0x08)
- Payload length: Variable
- Payload structure:
  struct {
      uint32_t timestamp_ms;
      uint16_t event_id;
      uint16_t event_data;
  }

### ERROR_STATUS (0x09)
- Payload length: 48
- Payload: All error counters (see Device Health Model)

### PING (0x0A)
- Payload length: 4
- Payload: `uint32_t challenge`
- Response: PONG with same challenge

### PONG (0x0B)
- Payload length: 4
- Payload: `uint32_t challenge` (echoed)

## Configuration IDs (SET_CONFIG/GET_CONFIG)

| ID | Name | Type | Range | Description |
|----|------|------|-------|-------------|
| `0x0001` | `SAMPLE_INTERVAL_MS` | uint32_t | 100–60000 | Sensor sampling period |
| `0x0002` | `SENSOR_ENABLE_MASK` | uint16_t | bitmask | Enable/disable sensors |
| `0x0003` | `TELEMETRY_RATE_HZ` | uint16_t | 1–100 | Telemetry publish rate |
| `0x0004` | `WATCHDOG_ENABLE` | uint8_t | 0/1 | Enable watchdog |

## Error Codes (NACK)

| Code | Name | Description |
|------|------|-------------|
| `0x0001` | `ERR_INVALID_CONFIG_ID` | Unknown configuration ID |
| `0x0002` | `ERR_CONFIG_OUT_OF_RANGE` | Value outside valid range |
| `0x0003` | `ERR_INVALID_PAYLOAD_LENGTH` | Payload length mismatch for command |
| `0x0004` | `ERR_SENSOR_UNAVAILABLE` | Sensor not present or failed |
| `0x0005` | `ERR_BUSY` | Device busy, retry later |
| `0x0006` | `ERR_INTERNAL` | Internal firmware error |
| `0x0007` | `ERR_PROTOCOL_VERSION` | Unsupported protocol version |
| `0x0008` | `ERR_FRAME_SYNC` | Framing, length, or `NSS` boundary fault |

## Sequence Number Rules

- 16-bit unsigned, little-endian
- Each sender maintains its own transmit sequence space
- Increment for each newly transmitted logical message
- Wraparound at 0xFFFF → 0x0000 (use modular/windowed comparisons rather than raw `<=` lockouts)
- **Reboot / epoch hygiene**: Never rely solely on a persisted `last_seq` across power cycles (risks asymmetric reboot livelock or replay ambiguity). Pair sequence tracking with a session/boot epoch or resync handshake in authenticated/v2 profiles.
- Host detects duplicates and gaps; downstream consumers record dropped counts and reset/warm up stateful filters across gaps or epoch jumps
- Device matches ACK/NACK to request sequence
- Counters maintained for: duplicates, gaps, stale responses, and resync/epoch resets

## DATA_READY Signaling

- **Electrical**: Active-high, level-held (not pulsed)
- **Assertion**: When ≥1 complete response/telemetry frame staged in TX buffer
- **Deassertion**: After all pending frames consumed/acknowledged per protocol
- **Pi IRQ**: Configured as rising-edge or level-high (validated on hardware)
- **Buffer Safety**: Double-buffered TX shadow-swap with explicit DMA ownership; never mutate an active DMA buffer in place; stage a valid idle/status frame on underrun

## Parser Behavior (Both Sides)

Reject, count, and safely recover from:

1. Wrong magic (`!= 0x454C`)
2. Unsupported protocol version (`!= 0x01`) — reject before parsing variable fields to prevent downgrade
3. Unknown message type or unauthorized command for sender role
4. Payload length > 48 or mismatch against actual clocked bytes before `NSS` rises
5. Invalid CRC
6. Non-zero reserved fields
7. Invalid command payload length
8. Invalid configuration value
9. Duplicate command sequence (non-idempotent commands)
10. Premature `NSS` deassertion / short transfer

**Recovery & `RESYNC` bounds**: On framing/length/`NSS` faults, drop the partial frame, increment the corresponding error counter, abort/flush RX/TX DMA and FIFOs, and re-arm at a clean `NSS` boundary. Bound `RESYNC` with a retry count and wall-clock timeout; on exhaustion, escalate to `DEGRADED`/`FAULTED` and hold TX on a valid status/error frame.

**Idempotency**: SET_CONFIG is idempotent (set-to-value). Retries safe.

## SPI Configuration

| Parameter | Value |
|-----------|-------|
| Mode | 0 (CPOL=0, CPHA=0) |
| Bit Order | MSB First |
| Word Size | 8 bits |
| Clock Rate | Start 1 MHz, target 5–10 MHz |
| Chip Select | Active low (CE0) |
| Transfer Size | 64 bytes fixed |

## Versioning

- Protocol version in frame (byte 2)
- Firmware version in GET_STATUS response
- Driver version in sysfs/module info
- Daemon version in startup log

Version mismatch: Device responds with NACK `ERR_PROTOCOL_VERSION` or `ERROR_STATUS` frame.