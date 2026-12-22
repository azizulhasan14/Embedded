# EdgeLink: STM32-to-Linux Embedded Device Platform

An integrated embedded platform demonstrating firmware, Linux kernel driver, and hardware verification skills.

## Overview

EdgeLink connects an STM32F446RE microcontroller (NUCLEO-F446RE board) to a Raspberry Pi 4 via SPI. The STM32 acquires sensor data and provides a low-level control interface, while the Raspberry Pi runs Linux and manages the STM32 through a custom SPI protocol and a Linux kernel SPI protocol driver.

## System Components

1. **STM32 Firmware** (C, FreeRTOS) - Sensor acquisition, peripheral control, SPI target protocol
2. **SPI Protocol** - Framed communication with CRC, sequence numbers, versioning
3. **Linux Kernel Driver** - SPI protocol driver with Device Tree binding, IRQ handling, userspace API
4. **Userspace Daemon** (C) - Device management, telemetry forwarding, systemd service
5. **HIL Test Framework** (Python/pytest) - Hardware-in-the-loop validation
6. **Yocto Layer** (Optional) - Embedded Linux packaging

## Hardware

- **STM32**: NUCLEO-F446RE (STM32F446RET6)
- **Host**: Raspberry Pi 4
- **Sensor**: BMP180 I2C barometer (temperature and pressure; no humidity)
- **Interface**: SPI2 (PB12/PB13/PB14/PB15) + DATA_READY (PC7) + I2C1 (PB8/PB9)

## Quick Start

```bash
# Build firmware (requires STM32CubeIDE/toolchain)
./scripts/build_firmware.sh

# Build kernel driver (on Raspberry Pi)
./scripts/build_driver.sh

# Run unit tests
./scripts/run_unit_tests.sh

# Run HIL tests (requires hardware)
./scripts/run_hil.sh
```

## Documentation

- [System Architecture](docs/system_architecture.md)
- [Hardware Interface](docs/hardware_interface.md)
- [Protocol Specification](docs/protocol_spec.md)
- [Requirements](docs/requirements.md)
- [Verification Plan](docs/verification_plan.md)
- [Known Issues](docs/known_issues.md)
- [Requirements Traceability](docs/requirements_traceability.csv)
- [Fault Matrix](docs/fault_matrix.md)
- [Board Identification](docs/board_identification.md)
- [Architecture Decisions](docs/decisions/)

## License

MIT License - see [LICENSE](LICENSE) for details.
