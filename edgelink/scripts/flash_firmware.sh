#!/bin/bash
# Flash firmware to STM32 via ST-LINK
# Requires: stlink-tools (st-flash) or STM32CubeProgrammer

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
FIRMWARE_BIN="${1:-$REPO_ROOT/firmware/stm32/build/edgelink_firmware.bin}"

echo "Flashing firmware: $FIRMWARE_BIN"

if [[ ! -f "$FIRMWARE_BIN" ]]; then
    echo "ERROR: Firmware binary not found at $FIRMWARE_BIN"
    echo "Build firmware first: ./scripts/build_firmware.sh"
    exit 1
fi

# Option 1: st-flash (stlink-tools)
if command -v st-flash &> /dev/null; then
    echo "Using st-flash..."
    st-flash --reset write "$FIRMWARE_BIN" 0x08000000
    echo "Flash complete."
    exit 0
fi

# Option 2: STM32CubeProgrammer CLI
if command -v STM32_Programmer_CLI &> /dev/null; then
    echo "Using STM32CubeProgrammer..."
    STM32_Programmer_CLI -c port=SWD -w "$FIRMWARE_BIN" 0x08000000 -v -rst
    echo "Flash complete."
    exit 0
fi

# Option 3: OpenOCD + GDB
if command -v openocd &> /dev/null && command -v arm-none-eabi-gdb &> /dev/null; then
    echo "Using OpenOCD + GDB..."
    echo "Run in another terminal: openocd -f interface/stlink.cfg -f target/stm32f4x.cfg"
    echo "Then run: arm-none-eabi-gdb $FIRMWARE_BIN -ex 'target remote localhost:3333' -ex 'load' -ex 'monitor reset halt' -ex 'quit'"
    exit 0
fi

echo "ERROR: No flashing tool found."
echo "Install one of:"
echo "  - stlink-tools (st-flash)"
echo "  - STM32CubeProgrammer"
echo "  - openocd + arm-none-eabi-gdb"
exit 1