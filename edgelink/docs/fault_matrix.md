# Fault Injection Coverage Matrix

## Overview

This document defines the fault injection test coverage for EdgeLink Version 1. It maps fault types to injection methods, detection points, expected error handling, and recovery behavior.

## Fault Categories

Faults are categorized by system layer:

| Category | Description | Injection Method |
|----------|-------------|------------------|
| **Protocol** | Invalid/corrupted frames at SPI bus | Test tool, firmware hook |
| **Communication** | SPI transfer errors, timeouts | Hardware fault mode, test hooks |
| **Sensor** | Invalid/missing sensor data | Sensor disconnect, mock failure |
| **MCU State** | Resets, faults, hangs | Watchdog reset, software reset |
| **Power** | Temporary power loss, brownout | Hardware power cycle |
| **Software** | Daemon crash, driver unload | Signal termination, rmmod |

---

## Detailed Fault Matrix

### Protocol Faults

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-001 | Corrupted CRC | Python test tool modifies CRC in-flight | SPI driver CRC check | `crc_errors` counter | Frame dropped, error reported |
| FT-002 | Wrong magic bytes | Test tool sends `0x0000` magic | Protocol magic validation | `invalid_frames` counter | Frame rejected, NACK with error |
| FT-003 | Invalid protocol version | Test tool sends version `!= 0x01` | Version validation | `invalid_frames` counter | NACK, driver ignores |
| FT-004 | Unknown message type | Test tool sends type `0xFF` | Message type validation | `invalid_frames` counter | NACK, error logged |
| FT-005 | Oversized payload | Test tool claims payload > 48 | Payload length check | `invalid_frames` counter | Frame rejected, CRC errors may occur |
| FT-006 | Reserved field non-zero | Protocol test tool sets reserved = 0xAA | Reserved field validation | `invalid_frames` counter | Frame rejected |
| FT-007 | Invalid sequence (gap) | Host skips sequence number | Sequence gap detection | `gap_counter`, `duplicate_counter` | Event logged, next frame processed |
| FT-008 | Duplicate sequence | Host replays same sequence | Sequence duplicate detection | `duplicate_counter` | Duplicate counted, NACK sent |
| FT-009 | Stale response | Device sends old sequence | Host sequence tracking | `stale_counter` | Stale response dropped |

### Communication Faults

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-101 | SPI transfer timeout | Delay SPI clock > timeout | Driver SPI timeout | `spi_timeouts` counter | Retry once, then fail gracefully |
| FT-102 | DATA_READY glitch | GPIO held high/low unexpectedly | IRQ handler | `irq_errors` counter | Event queued or dropped per policy |
| FT-103 | Chip select violation | CS asserted during transfer | Hardware behavior | `spi_bus_errors` | Frame corruption, CRC error |
| FT-104 | Buffer overrun | Stop reading for extended period | Firmware telemetry queue | `queue_overruns` counter | Oldest data dropped (overwrite policy) |
| FT-105 | Queue full | Fast producer, stopped consumer | Kernel RX queue | `queue_drops` counter | New frames dropped, counter incremented |

### Sensor Faults

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-201 | Sensor I2C timeout | Disconnect sensor mid-read | I2C timeout in firmware | `sensor_comm_errors` | Retry N times, then mark sensor unavailable |
| FT-202 | Invalid sensor value | Mock sensor returns NaN/0x7FFF | Sensor validation layer | `sensor_invalid_count` | Value marked invalid, previous cached |
| FT-203 | Sensor out of range | Mock returns out-of-spec value | Boundary validation | `sensor_invalid_count` | Value rejected, error reported |
| FT-204 | Sensor address not found | No pull-ups on I2C lines | I2C probe on startup | `sensor_unavailable` flag | System degrades, sensor marked unavailable |
| FT-205 | Sensor data corruption | Bit flip in I2C data | Checksum/range check | `sensor_invalid_count` | Retry or reject data |

### MCU State Faults

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-301 | Unexpected reset | Watchdog reset | Boot sequence | `reset_count`, version check | Full reinitialization, driver reprobe |
| FT-302 | Firmware hang | Infinite loop in ISR | Watchdog | `watchdog_resets` | MCU resets via IWDG |
| FT-303 | Task starvation | High-priority task loops | Stack monitoring | `task_stall_counter` | Task switched or watchdog reset |

### Software Faults

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-401 | Daemon crash | SIGKILL to daemon process | systemd service failure | Service restart counter | Daemon restarts via systemd |
| FT-402 | Driver module removal | rmmod while device connected | Driver remove callback | `device_removed` state | Device node closed, cleanup |
| FT-403 | Device unplugged | SPI disconnect + power off | IRQ or transfer error | `device_present` flag | Driver marks offline, daemon retries |
| FT-404 | Configuration error | Write invalid config value | Config validation | `config_errors` counter | NACK returned, config unchanged |

### Network Faults (Daemon)

| Test ID | Fault Type | Injection Method | Detection Point | Counter/Status | Expected Recovery |
|---------|------------|------------------|-----------------|----------------|-------------------|
| FT-501 | Network disconnect | iptables DROP all | Socket write error | `network_disconnects` | Reconnect with exponential backoff |
| FT-502 | TCP connection reset | tc qdisc add loss 100% | Connection error | `network_resets` | Reconnect attempt |
| FT-503 | Slow network | tc qdisc delay 5000ms | Send timeout | `send_timeouts` | Queue telemetry, continue local operation |

---

## Injection Implementation Details

### Python Test Tool

The `tests/fault_injection/` directory contains Python scripts that use direct SPI access (via spidev) to inject protocol faults:

```python
# Corrupt CRC example (tests/fault_injection/corrupt_frames.py)
def inject_crc_error(frame):
    """Modify CRC field to cause validation failure."""
    frame[62:64] = b'\x00\x00'  # Zero CRC
    return frame
```

### Firmware Test Hooks

For certain faults, the STM32 firmware includes test-only compile-time options:

```c
#ifdef FAULT_INJECTION_TEST
    // Force error conditions for testing
    if (test_mode_force_crc_error) {
        frame->crc16 = 0x0000;
    }
#endif
```

### Kernel Test Module

For kernel-specific fault testing, a test-only kernel module can:

- Manipulate device tree properties at runtime
- Force IRQ line assertions
- Simulate SPI transfer failures

---

## Coverage Summary

| Layer | Total Faults | Covered | Not Covered |
|-------|--------------|---------|-------------|
| Protocol | 9 | 9 | 0 |
| Communication | 5 | 4 | 1 |
| Sensor | 5 | 5 | 0 |
| MCU State | 3 | 2 | 1 |
| Software | 4 | 3 | 1 |
| Network | 3 | 3 | 0 |
| **Total** | **29** | **26** | **3** |

### Not Covered Faults

| Fault ID | Reason Not Covered |
|----------|---------------------|
| FT-102 | DATA_READY glitch difficult without hardware manipulation |
| FT-302 | Firmware hang requires test-mode specific implementation |
| FT-413 | Device unplug detection requires hardware removal |

---

## Verification Requirements

Each fault injection test must verify:

1. **Fault detection**: The fault is detected at the specified point
2. **Counter increment**: The appropriate error counter is incremented
3. **Recovery**: The system recovers to a known state
4. **No silent failure**: No data is silently lost or corrupted
5. **Log evidence**: Event is logged for post-mortem analysis

### Test Command Reference

```bash
# Protocol fault tests
python -m pytest tests/hil/test_protocol.py::test_crc_injection
python -m pytest tests/hil/test_protocol.py::test_invalid_message_type
python -m pytest tests/hil/test_protocol.py::test_sequence_gap

# Communication fault tests
python -m pytest tests/hil/test_commands.py::test_spi_timeout
python -m pytest tests/integration/test_driver.py::test_queue_overflow

# Sensor fault tests
python -m pytest tests/hil/test_sensor_faults.py
```

---

## Fault Counter Definitions

| Counter Name | Location | Incremented When |
|--------------|----------|-------------------|
| `crc_errors` | Driver, Firmware | Invalid CRC in received frame |
| `invalid_frames` | Driver, Firmware | Magic, version, length, or type error |
| `gap_counter` | Driver | Sequence number gap detected |
| `duplicate_counter` | Driver | Duplicate sequence received |
| `stale_counter` | Driver | Stale/processed sequence received |
| `spi_timeouts` | Driver | SPI transfer timeout |
| `queue_drops` | Driver | Frame dropped due to full queue |
| `queue_overruns` | Firmware | Telemetry queue overwrite |
| `sensor_comm_errors` | Firmware | I2C read/write failure |
| `sensor_invalid_count` | Firmware | Invalid sensor data |
| `reset_count` | Firmware | Number of watchdog resets |
| `network_disconnects` | Daemon | Network connection lost |
| `network_resets` | Daemon | TCP connection reset |

---

## Future Enhancements

Planned for Version 2+:

- Hardware-based fault injection via programmable logic
- Continuous fault monitoring in production
- Fault injection during soak testing
- Automated fault recovery verification

---

*Last updated: Week 2 freeze*  
*Next review: End of Phase 2 (Week 8)*