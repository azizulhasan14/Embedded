# Known Issues and Limitations

## Version 1 (Initial Release)

This document captures known limitations, unresolved issues, and constraints for EdgeLink Version 1. Issues should be addressed in future versions or documented work-arounds.

---

## Hardware Limitations

### Issue HW-001: Single SPI Master (Raspberry Pi)
**Severity**: Design limitation  
**Impact**: The Raspberry Pi 4 is the sole SPI master. The STM32 cannot initiate SPI transfers.  
**Mitigation**: Use DATA_READY GPIO for STM32-to-Pi signaling. This is already designed into the protocol.

### Issue HW-002: SPI Clock Speed Conservative
**Severity**: Performance limitation  
**Impact**: Initial SPI clock starts at 1 MHz and targets 5-10 MHz. Actual throughput may be limited during initial bring-up.  
**Status**: Under investigation - need hardware validation.  
**Future**: Measure actual signal integrity and increase clock as validated.

### Issue HW-003: Nucleo Board Power Limitations
**Severity**: Power constraint  
**Impact**: NUCLEO-F446RE is limited to USB power. High-current peripherals may require external power.  
**Mitigation**: Use onboard 3.3V regulator; monitor current draw. For sensors requiring more power, use external supply.

### Issue HW-004: User LED on PA5 Reserved
**Severity**: Pin availability  
**Impact**: PA5 is connected to User LED LD2. SPI clock signal avoided to prevent LED loading.  
**Mitigation**: SPI2 signals used on PB12/PB13/PB14/PB15 instead of SPI1 on PA5/PA6/PA7.

---

## Firmware Limitations

### Issue FW-001: Bare-Metal First Approach
**Severity**: Feature gap  
**Impact**: Initial firmware uses direct register access without HAL abstractions.  
**Status**: Planned - HAL adoption in future iteration after bare-metal path validated.

### Issue FW-002: No RTOS Scheduler Yet
**Severity**: Architecture limitation  
**Impact**: Current firmware uses polling loops. No task-based concurrency.  
**Status**: Planned - FreeRTOS integration in Week 6 per project schedule.

### Issue FW-003: Single Sensor Support
**Severity**: Scope limitation  
**Impact**: Only one I2C sensor (BMP180 pressure/temperature) supported in initial implementation.
**Mitigation**: Sensor driver architecture designed for extensibility to multiple sensors.

### Issue FW-004: No EEPROM/Flash Storage
**Severity**: Feature gap  
**Impact**: No persistent storage for calibration data or configuration backup.  
**Future**: Will need external flash or use internal flash for critical data.

---

## Protocol Limitations

### Issue PROTO-001: Fixed Frame Size
**Severity**: Efficiency limitation  
**Impact**: All frames are 64 bytes regardless of payload size. Small payloads waste bandwidth.  
**Status**: By design for Version 1 - simplifies DMA configuration.

### Issue PROTO-002: Single Master (Pi) Sequence Numbers
**Severity**: Design limitation  
**Impact**: Host maintains sequence numbers. Device maintains separate sequence space for responses.  
**Mitigation**: Sequence numbers match in ACK/NACK for request-response correlation.

### Issue PROTO-003: No Encryption/Authentication
**Severity**: Security limitation  
**Impact**: Protocol has no message authentication or encryption. On a physical SPI bus with direct wiring, this is acceptable for Version 1.  
**Future**: Consider adding message authentication for longer cables or exposed bus scenarios.

---

## Linux Driver Limitations

### Issue LDRV-001: Single Device Instance
**Severity**: Architecture limitation  
**Impact**: Driver supports only one EdgeLink device at a time. Multiple devices require instance management.  
**Future**: Can be extended with device-specific minor numbers if needed.

### Issue LDRV-002: No Sysfs Attributes for All Counters
**Severity**: Interface design choice  
**Impact**: Not all error counters exposed via sysfs. Primary statistics via IOCTL or `/sys/class/edgelink/`.  
**Rationale**: Avoids sysfs bloat; keeps API focused.

### Issue LDRV-003: No Userspace SPI Bypass
**Severity**: Feature gap  
**Impact**: No direct userspace access to raw SPI for debugging without spidev binding.  
**Mitigation**: Can unbind driver and bind spidev for debugging.

### Issue LDRV-004: KUnit Tests Not Yet Implemented
**Severity**: Test coverage gap  
**Impact**: Kernel logic tests for frame parsing, CRC, sequence handling not yet written.  
**Status**: Planned for Week 14 per project schedule.

---

## Userspace Daemon Limitations

### Issue USR-001: Single Telemetry Stream
**Severity**: Scope limitation  
**Impact**: Daemon exposes single telemetry stream. No fan-out to multiple consumers.  
**Future**: Can add multiplexed output or multiple device support.

### Issue USR-002: TCP Only (No MQTT Yet)
**Severity**: Feature gap  
**Impact**: Network publisher supports TCP only; MQTT integration not yet implemented.  
**Future**: Can be added after TCP foundation validated.

### Issue USR-003: No Configuration Persistence
**Severity**: Feature gap  
**Impact**: Configuration values not saved across daemon restarts.  
**Mitigation**: Use systemd unit file with environment variables or simple config file.

---

## Test Framework Limitations

### Issue TEST-001: HIL Tests Require Physical Hardware
**Severity**: Access limitation  
**Impact**: Integration and HIL tests cannot run in CI without physical hardware setup.  
**Mitigation**: Unit tests cover protocol logic; CI runs on available hardware or mocked tests.

### Issue TEST-002: Fault Injection Uses Test Hooks
**Severity**: Test design choice  
**Impact**: Some faults require modified firmware builds (test-only hooks).  
**Mitigation**: Use deterministic test modes and Python reference implementation for comprehensive coverage.

---

## Build/System Limitations

### Issue BUILD-001: STM32CubeIDE Toolchain Dependency
**Severity**: Toolchain limitation  
**Impact**: Recommended toolchain is STM32CubeIDE. Arm GNU Toolchain is secondary.  
**Status**: Both paths supported via build scripts; CubeIDE recommended for generated code.

### Issue BUILD-002: Driver Build Requires Pi Kernel Headers
**Severity**: Build requirement  
**Impact**: Kernel driver must be built on target Raspberry Pi or against matching headers.  
**Mitigation**: Document kernel version dependency in build scripts.

### Issue BUILD-003: Python Dependencies Version Locks
**Severity**: Dependency management  
**Impact**: Some Python packages have version constraints for CI stability.  
**Mitigation**: requirements.txt specifies tested versions.

---

## Recovery Limitations

### Issue RECOVERY-001: MCU Reset Requires Power Cycle or SWD
**Severity**: Recovery method  
**Impact**: MCU reset through SPI is not supported in Version 1.  
**Mitigation**: Use hardware reset button or ST-LINK for MCU reset. Software reset via watchdog possible if watchdog enabled.

### Issue RECOVERY-002: Driver Cannot Force MCU Reset
**Severity**: Feature gap  
**Impact**: Daemon/driver cannot reset the STM32 MCU.  
**Mitigation**: Document manual reset procedure; possible future extension via GPIO reset line.

---

## Known Bugs (to be filled as discovered)

*None currently documented. Add new bugs as discovered during development and verification.*

---

## Workarounds Summary

| Issue ID | Quick Workaround |
|----------|------------------|
| HW-002 | Use 1-2 MHz SPI clock during early testing |
| LDRV-004 | Use Python protocol reference for kernel logic testing |
| USR-002 | Configure TCP endpoint and use netcat for testing |
| TEST-001 | Run unit tests locally; hardware tests on dedicated setup |

---

## Future Resolution Target

Most limitations are planned to be addressed in Version 2 or later iterations. Priority for fixes follows the project's 24-week development schedule with extensions and improvements.

*Last updated: Week 2 freeze*  
*Next review: End of Phase 1 (Week 5)*
