# Build and Test Scripts

## Scripts

| Script | Purpose |
|--------|---------|
| `build_firmware.sh` | Build STM32 firmware |
| `build_driver.sh` | Build Linux kernel driver |
| `build_daemon.sh` | Build userspace daemon |
| `run_unit_tests.sh` | Run all unit tests |
| `run_hil.sh` | Run HIL test suite |
| `collect_logs.sh` | Collect logs from test run |
| `flash_firmware.sh` | Flash firmware to STM32 via ST-LINK |

## Usage

All scripts should be run from the repository root:

```bash
# Build everything
./scripts/build_firmware.sh
./scripts/build_driver.sh
./scripts/build_daemon.sh

# Run tests
./scripts/run_unit_tests.sh
./scripts/run_hil.sh

# Flash firmware (requires ST-LINK)
./scripts/flash_firmware.sh
```

## Configuration

Scripts read configuration from `scripts/config.sh` (create from `scripts/config.sh.example`):

```bash
# Example config.sh
export STM32_TOOLCHAIN_PATH="/opt/st/stm32cubeide_1.15.0/tools/bin"
export PI_HOST="raspberrypi.local"
export PI_USER="pi"
export KERNEL_SRC="/lib/modules/$(uname -r)/build"
```