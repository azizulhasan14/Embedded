#!/bin/bash
# Flash firmware to STM32 via ST-LINK attached to the Raspberry Pi.
# Delegates to firmware/stm32/scripts/flash_and_verify.sh, which pushes the
# image to the Pi, flashes with OpenOCD, verifies readback/running state/UART.
#
# Environment:
#   PI=user@host   Pi with the ST-Link attached (default azizulhasan@10.0.0.103)
#   SSH_PASS=...   password for sshpass (otherwise uses ssh keys/config)

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
FIRMWARE_BIN="${1:-$REPO_ROOT/firmware/stm32/build/edgelink_firmware.bin}"

if [[ ! -f "$FIRMWARE_BIN" ]]; then
    echo "ERROR: Firmware binary not found at $FIRMWARE_BIN"
    echo "Build firmware first: ./scripts/build_firmware.sh"
    exit 1
fi

exec bash "$REPO_ROOT/firmware/stm32/scripts/flash_and_verify.sh" "$FIRMWARE_BIN"
