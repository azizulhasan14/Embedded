# SPI Protocol Library

Shared protocol implementation for both STM32 firmware and Linux driver.

## Structure

```
protocol/
├── include/        # Public C headers
│   └── edgelink_protocol.h
├── src/            # C implementation
│   ├── edgelink_protocol.c
│   ├── crc16.c
│   └── crc16.h
├── python/         # Python reference implementation
│   ├── __init__.py
│   ├── protocol.py
│   └── crc16.py
├── test_vectors/   # Known test vectors for CRC and frames
│   ├── crc16_vectors.json
│   └── frame_vectors.json
└── README.md
```

## Frame Format (Version 1)

Fixed 64-byte frame:

| Offset | Size | Field |
|--------|------|-------|
| 0      | 2    | magic (0x45 0x4C = "EL") |
| 2      | 1    | version (0x01) |
| 3      | 1    | message_type |
| 4      | 2    | sequence (little-endian) |
| 6      | 2    | payload_length (little-endian, 0-48) |
| 8      | 1    | flags |
| 9      | 1    | reserved0 (must be 0) |
| 10     | 48   | payload |
| 58     | 4    | reserved1 (must be 0) |
| 62     | 2    | crc16 (little-endian, CCITT-FALSE) |

## CRC

CRC-16/CCITT-FALSE:
- Polynomial: 0x1021
- Initial: 0xFFFF
- No reflection
- Final XOR: 0x0000

## Message Types

| Value | Name | Direction |
|-------|------|-----------|
| 0x01 | HOST_NOP | Host → Device |
| 0x02 | GET_STATUS | Host → Device |
| 0x03 | SET_CONFIG | Host → Device |
| 0x04 | GET_CONFIG | Host → Device |
| 0x05 | ACK | Device → Host |
| 0x06 | NACK | Device → Host |
| 0x07 | TELEMETRY | Device → Host |
| 0x08 | EVENT | Device → Host |
| 0x09 | ERROR_STATUS | Device → Host |
| 0x0A | PING | Host → Device |
| 0x0B | PONG | Device → Host |

## Build C Library

```bash
mkdir build && cd build
cmake ..
make
```

## Python Usage

```python
from protocol.python import protocol, crc16

frame = protocol.encode_get_status(seq=1)
crc = crc16.crc16_ccitt_false(frame[:-2])
```