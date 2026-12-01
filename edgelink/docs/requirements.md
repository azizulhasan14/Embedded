# Requirements

This document captures the functional and non-functional requirements for EdgeLink Version 1.

## Requirement ID Format

- **FW-XXX**: STM32 Firmware requirements
- **PROTO-XXX**: SPI Protocol requirements
- **LDRV-XXX**: Linux Driver requirements
- **USR-XXX**: Userspace Daemon requirements
- **VER-XXX**: Verification requirements

---

## FW-XXX: STM32 Firmware Requirements

| ID | Requirement | Priority | Verification |
|----|-------------|----------|--------------|
| FW-001 | MCU initializes required clocks and configured peripherals | Must | Startup test, register inspection |
| FW-002 | Firmware reports defined startup/ready state after successful init | Must | Boot test, state observation |
| FW-003 | Firmware periodically samples configured sensor(s) | Must | Sample-count and timestamp tests |
| FW-004 | Sensor measurements validated before publication | Must | Boundary and invalid-data tests |
| FW-005 | Sensor communication failures detected and counted | Must | Sensor disconnect/fault test |
| FW-006 | Firmware exposes device status record | Must | Protocol query test |
| FW-007 | Firmware supports documented configuration commands | Must | Command tests and readback |
| FW-008 | Firmware uses bounded queue/buffer for telemetry | Must | Queue boundary and overflow tests |
| FW-009 | Firmware records acquisition, protocol, sensor error counters | Must | Counter tests |
| FW-010 | Firmware maintains defined watchdog policy | Must | Fault/recovery test |
| FW-011 | Firmware does not block high-priority acquisition on host comms | Should | Timing and queue-pressure tests |
| FW-012 | Firmware handles invalid protocol frames without applying command | Must | CRC/length/version tests |
| FW-013 | Firmware reports protocol and firmware versions | Must | Version query test |
| FW-014 | Firmware reset returns to known documented state | Must | Reset test |

---

## PROTO-XXX: SPI Protocol Requirements

| ID | Requirement | Priority | Verification |
|----|-------------|----------|--------------|
| PROTO-001 | All wire frames have fixed documented size (64 bytes) in Version 1 | Must | Parser and byte-level tests |
| PROTO-002 | Frame magic (0x45 0x4C) and protocol version checked | Must | Bad magic/version tests |
| PROTO-003 | Message type checked against supported values | Must | Unsupported message tests |
| PROTO-004 | Payload length cannot exceed defined maximum (48 bytes) | Must | Boundary tests |
| PROTO-005 | CRC checked before payload acted upon | Must | CRC corruption tests |
| PROTO-006 | Sequence numbers allow duplicate/gap detection | Must | Reorder/duplicate tests |
| PROTO-007 | Reserved fields have documented required values (zero) | Must | Reserved-field tests |
| PROTO-008 | Host and device have documented full-duplex/pipeline semantics | Must | Protocol conformance tests |
| PROTO-009 | Host can detect stale, malformed, or missing responses | Must | Timeout and stale-response tests |
| PROTO-010 | Protocol version mismatch produces defined error | Must | Version mismatch test |

---

## LDRV-XXX: Linux Driver Requirements

| ID | Requirement | Priority | Verification |
|----|-------------|----------|--------------|
| LDRV-001 | Driver matches device using documented Device Tree compatible string | Must | Binding and probe test |
| LDRV-002 | Driver validates SPI configuration and transfer status | Must | Probe/transfer tests |
| LDRV-003 | Driver requests and handles data-ready interrupt through Linux IRQ APIs | Must | Interrupt integration test |
| LDRV-004 | Hard IRQ handler performs no sleepable SPI operation | Must | Code review and design inspection |
| LDRV-005 | Driver validates frames before exposing data to userspace | Must | Malformed-frame tests |
| LDRV-006 | Driver buffers received records using bounded queue | Must | Full/empty boundary tests |
| LDRV-007 | Userspace can block waiting for telemetry (poll) | Must | `poll()` integration test |
| LDRV-008 | Userspace can use nonblocking read behavior | Must | `O_NONBLOCK` test |
| LDRV-009 | Driver supports documented command writes | Must | Write/command test |
| LDRV-010 | Driver exposes useful status and error counters | Must | ABI/sysfs or ioctl readback tests |
| LDRV-011 | Driver handles missing or resetting MCU without kernel crash | Must | Disconnect/reset test |
| LDRV-012 | Driver releases all resources on probe failure and remove | Must | Failure-path review and unload test |
| LDRV-013 | Shared state protected by suitable kernel synchronization primitives | Must | Concurrency review and stress test |
| LDRV-014 | Driver reports meaningful errors and does not silently drop data | Must | Error-path tests |
| LDRV-015 | Driver builds against documented kernel version/configuration | Must | Reproducible build test |

---

## USR-XXX: Userspace Daemon Requirements

| ID | Requirement | Priority | Verification |
|----|-------------|----------|--------------|
| USR-001 | Daemon opens documented device node (/dev/edgelink0) | Must | Startup test |
| USR-002 | Daemon detects missing device and reports useful error | Must | Missing-device test |
| USR-003 | Daemon reads telemetry using documented ABI | Must | Integration test |
| USR-004 | Daemon sends configuration commands | Must | Command/readback test |
| USR-005 | Daemon handles signals and exits cleanly | Must | Shutdown test |
| USR-006 | Daemon reconnects/reopens device after recoverable failure | Should | Recovery test |
| USR-007 | Daemon logs version, status, and errors | Must | Log review |
| USR-008 | Daemon forwards telemetry over documented network interface | Must | Network integration test |
| USR-009 | Daemon runs under systemd with explicit service dependencies/restart policy | Must | Service lifecycle test |

---

## VER-XXX: Verification Requirements

| ID | Requirement | Priority | Verification |
|----|-------------|----------|--------------|
| VER-001 | Firmware logic has host-runnable unit tests where practical | Must | Unit-test report |
| VER-002 | Protocol encode/decode logic has deterministic tests | Must | Protocol test report |
| VER-003 | Suitable kernel logic has KUnit tests | Should | KUnit results |
| VER-004 | Physical tests can run from clean documented command | Must | HIL smoke run |
| VER-005 | Failures preserve logs and configuration | Must | Failure artifact review |
| VER-006 | Tests identify device and firmware versions | Must | Test report metadata |
| VER-007 | Fault-injection tests cover malformed frames and communication loss | Must | Fault matrix |
| VER-008 | Long-duration test records duration, counts, and errors | Should | Stability report |
| VER-009 | Build and test status available in CI | Should | CI run |
| VER-010 | Every requirement has at least one planned verification method | Must | Traceability review |

---

## Non-Functional Requirements

| ID | Requirement | Target |
|----|-------------|--------|
| NFR-001 | SPI clock frequency | ≥ 1 MHz, target 5-10 MHz |
| NFR-002 | Telemetry latency (sensor to network) | < 100 ms p99 |
| NFR-003 | Sustained telemetry rate | ≥ 10 Hz per sensor |
| NFR-004 | Firmware RAM usage | < 64 KB |
| NFR-005 | Firmware Flash usage | < 256 KB |
| NFR-006 | Driver memory footprint | < 64 KB kernel memory |
| NFR-007 | Daemon CPU usage (idle) | < 1% |
| NFR-008 | Daemon memory usage | < 10 MB RSS |
| NFR-009 | Build reproducibility | Clean checkout builds identically |
| NFR-010 | Test determinism | Same config = same results |

---

## Traceability

Each requirement maps to:
1. Implementation module(s)
2. Test case(s)
3. Documentation section(s)

See `docs/requirements_traceability.csv` for full matrix.