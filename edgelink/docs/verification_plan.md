# Verification Plan

## Verification Strategy

Verification is continuous across the 24-week project, not a final-phase activity. Each layer feeds into the next.

## Verification Layers

| Layer | Target | Method | Tools |
|-------|--------|--------|-------|
| Static Analysis | C and kernel code quality | Compiler warnings, clang-tidy, checkpatch, sparse | GCC, Clang, sparse |
| Firmware Unit Tests | Protocol & hardware-independent logic | Host compiler, assert-based C tests via CTest | GCC, CMake, CTest |
| Firmware On-Target Tests | Actual STM32 peripheral behavior | UART console, debug probe, HIL | ST-LINK, GDB, OpenOCD |
| Protocol Tests | Frame encode/decode, error handling | C tests + independent Python reference | pytest, custom harness |
| Kernel Logic Tests | Frame parser, queue, status logic | KUnit + portable unit tests | KUnit, GCC |
| Driver Integration | SPI driver + device node | Raspberry Pi with STM32 | Custom test app, pytest |
| Userspace Integration | Daemon + device API | pytest invoking CLI/API | pytest, daemon binary |
| HIL System Tests | Full hardware/software stack | Python/pytest controlling physical setup | pytest, hardware fixtures |
| Reliability Tests | Long-running operation, recovery | Automated soak tests, logs, counters | pytest, custom soak runner |

## Test Framework Architecture

```
pytest runner
   |
   +-- fixture: platform discovery (board, firmware, kernel versions)
   +-- fixture: firmware version / host kernel version capture
   +-- fixture: log collection (dmesg, journal, firmware UART)
   +-- fixture: daemon control (start/stop/restart)
   +-- fixture: device reset control (MCU reset via GPIO or NRST)
   |
   +-- test_boot_and_probe.py
   +-- test_protocol.py
   +-- test_telemetry.py
   +-- test_commands.py
   +-- test_driver_recovery.py
   +-- test_sensor_faults.py
   +-- test_stress.py
   +-- test_soak.py
   |
   +-- results (JUnit XML + JSON summaries + logs)
```

## HIL Test Matrix

| Test ID | Scenario | Stimulus | Expected Result | Requirements |
|---------|----------|----------|-----------------|--------------|
| HIL-001 | Cold boot | Power/boot both boards in order | Device reaches ONLINE state | FW-001, FW-002, LDRV-001, LDRV-002 |
| HIL-002 | Firmware version | Query status via GET_STATUS | Correct version reported | FW-013, PROTO-002 |
| HIL-003 | Sensor acquisition | Read telemetry repeatedly | Well-formed values, valid status | FW-003, FW-004, LDRV-005, LDRV-007 |
| HIL-004 | Configuration write | Set valid sampling interval | ACK, readback matches | FW-007, PROTO-003, LDRV-009 |
| HIL-005 | Invalid configuration | Send out-of-range value | NACK, previous config preserved | FW-007, FW-012, PROTO-004 |
| HIL-006 | CRC corruption | Send invalid CRC frame | Frame rejected, error counter++ | PROTO-005, LDRV-005, FW-012 |
| HIL-007 | Invalid message type | Send unsupported type | Defined error, no state change | PROTO-003, LDRV-005 |
| HIL-008 | Oversized payload | Attempt payload > 48 | Rejected before OOB access | PROTO-004, LDRV-005 |
| HIL-009 | Sequence duplicate | Replay same sequence | Duplicate policy followed | PROTO-006, FW-012 |
| HIL-010 | Sequence gap | Skip sequence number | Gap detected and counted | PROTO-006 |
| HIL-011 | DATA_READY behavior | Cause telemetry pending | Host receives without short pulse | PROTO-008, LDRV-003 |
| HIL-012 | Sensor unavailable | Disconnect/disable sensor | Sensor fault reported, system controlled | FW-005, FW-008 |
| HIL-013 | MCU reset | Reset MCU while host running | Driver detects/reinitializes | FW-014, LDRV-011 |
| HIL-014 | Host daemon restart | Stop/start daemon | Driver stable, daemon resumes | LDRV-011, USR-006 |
| HIL-015 | Host reboot | Reboot Raspberry Pi | Driver/daemon return to ONLINE | LDRV-011, USR-009 |
| HIL-016 | SPI transfer error | Interrupt transfer path | Error counted, bounded retry | LDRV-002, LDRV-014 |
| HIL-017 | RX buffer full | Stop consumption, generate telemetry | Overflow policy + counter | LDRV-006, LDRV-014 |
| HIL-018 | Network outage | Disable network path | Local acquisition continues, reconnect | USR-008 |
| HIL-019 | Long-duration run | Run telemetry for defined duration | Counters/logs show no unexplained failures | VER-008 |
| HIL-020 | Repeated start/stop | Restart service/device repeatedly | No resource leak or stuck state | LDRV-012, USR-005 |

## Fault Injection Approach

Fault injection must be deterministic and bounded. Prefer software hooks over physically damaging conditions.

| Fault | Injection Method | Detection Point | Expected Counter/Code |
|-------|------------------|-----------------|----------------------|
| CRC corruption | Corrupt bytes in host test tool | Driver frame parser | CRC error counter++ |
| Invalid CRC | Force in test-only firmware build | Device parser | CRC error counter++ |
| Sensor read failure | Mockable sensor layer return error | Acquisition task | Sensor error counter++ |
| Delayed response | Test mode delay in protocol task | Host timeout | Host timeout counter++ |
| Suppressed telemetry | Test mode drop telemetry frames | Host sequence gap | Sequence gap counter++ |
| Daemon stop | systemctl stop edgelinkd | Driver queue full | Queue drop counter++ |
| MCU reset | Assert NRST via GPIO | Driver state machine | RECOVERING → ONLINE |
| Queue saturation | Pause consumption, generate load | Queue full policy | Drop counter per policy |

Each fault-injection test documents:
- Fault introduced and method
- Expected detection layer and counter
- Expected recovery behavior
- Normal operation restoration

## Reliability / Soak Testing

**Soak Test Configuration:**
- Duration: Start 1 hour, increase to 24+ hours after shorter tests pass
- Telemetry rate: 10 Hz
- Command rate: 1 Hz (mixed GET/SET)
- Network: Enabled with simulated latency

**Metrics Recorded:**
| Metric | Target |
|--------|--------|
| Total frames sent/received | 100% accounted |
| Valid frames | ≥ 99.99% |
| CRC failures | 0 (or documented) |
| Sequence gaps/duplicates | 0 (or documented) |
| SPI errors/timeouts | 0 |
| Firmware queue overruns | 0 |
| Kernel queue drops | 0 (per policy) |
| Sensor errors | 0 (or documented) |
| MCU resets | 0 |
| Daemon restarts | 0 |
| CPU/memory usage | Stable, no leaks |
| Test elapsed time | As configured |

**Evidence:** JUnit XML + JSON summary + logs + counter snapshots before/after.

## Performance Measurements

Measure, don't assume:

| Metric | Method | Configuration |
|--------|--------|---------------|
| Telemetry delivery latency (avg, p50, p99, max) | Timestamp at sensor vs. daemon receipt | 10 Hz, 1M SPI, Pi 4 |
| Sustained frames/second | Count over 60s window | Max sensor rate |
| Payload throughput | Bytes/sec at network output | Full telemetry payload |
| Daemon CPU utilization | `pidstat` / `top` | Idle + loaded |
| Kernel queue high-water | Driver statistics | Sustained load |
| Firmware queue high-water | Firmware counters | Sustained load |
| Sensor sampling jitter | Timestamp delta vs. period | Timer-triggered |
| Recovery time after MCU reset | Timestamp reset → ONLINE | Controlled reset |

**Report Must Include:** Test setup, sample count, clock speed, SPI mode/frequency, kernel release, firmware build, measurement method. Avoid single best-case values.

## CI Integration

### GitHub Actions (Host-Runnable)
- Format/lint
- Protocol unit tests (C + Python)
- Firmware host unit tests
- Daemon unit tests
- Kernel driver build (against pinned headers)
- Python HIL framework tests
- Documentation checks

### Self-Hosted Runner (Hardware)
- Hardware smoke test (HIL-001, HIL-002, HIL-003)
- Full HIL suite (on schedule or manual trigger)
- Soak tests (weekly)

### Artifacts
- JUnit XML for each test stage
- JSON summaries with counters
- Build artifacts (firmware.bin, driver.ko, daemon binary)
- Logs (dmesg, journal, firmware UART)

## Traceability

Every requirement (FW-XXX, PROTO-XXX, LDRV-XXX, USR-XXX, VER-XXX) maps to ≥1 test case.

Traceability matrix maintained in `docs/requirements_traceability.csv`:
```
Requirement ID, Test Layer, Test Case ID, Test File, Status
FW-001, Firmware Unit, FUT-001, test_startup.c, Planned
FW-001, HIL, HIL-001, test_boot_and_probe.py, Planned
PROTO-001, Protocol Unit, PUT-001, test_protocol.c, Planned
...
```

## Acceptance Criteria

### Version 1 Release Gate
- [ ] All Must-priority requirements have passing tests
- [ ] HIL smoke tests (HIL-001 through HIL-005) pass on hardware
- [ ] All fault-injection tests have reproducible results
- [ ] At least one soak test (≥ 4 hours) documented
- [ ] Performance measurements captured with methodology
- [ ] No unexplained kernel warnings/errors in release test
- [ ] Clean checkout builds and runs per README
- [ ] Known limitations documented in `docs/known_issues.md`

### Portfolio Release Gate
- [ ] README explains problem and architecture
- [ ] Hardware model and wiring documented with photos
- [ ] Tool versions recorded
- [ ] Build/run instructions tested by clean checkout
- [ ] Protocol specification published
- [ ] Driver/userspace API documented
- [ ] Test plan and traceability published
- [ ] Performance and stability reports published
- [ ] Short demonstration recording available
- [ ] Known limitations and future work explicit
- [ ] Resume bullets accurately reflect implementation
