#!/bin/bash
# Build Linux kernel driver
# Run on Raspberry Pi with kernel headers installed

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
DRIVER_DIR="$REPO_ROOT/linux/driver"

echo "Building Linux kernel driver..."
echo "Driver directory: $DRIVER_DIR"

# Determine kernel source directory
KERNEL_SRC="${KERNEL_SRC:-/lib/modules/$(uname -r)/build}"
if [[ ! -d "$KERNEL_SRC" ]]; then
    echo "ERROR: Kernel headers not found at $KERNEL_SRC"
    echo "Install with: sudo apt install linux-headers-$(uname -r)"
    exit 1
fi

echo "Using kernel source: $KERNEL_SRC"

cd "$DRIVER_DIR"
make KERNEL_SRC="$KERNEL_SRC" clean
make KERNEL_SRC="$KERNEL_SRC" -j$(nproc)

echo "Driver built: $DRIVER_DIR/edgelink_spi.ko"
echo ""
echo "To install:"
echo "  sudo cp edgelink_spi.ko /lib/modules/$(uname -r)/kernel/drivers/spi/"
echo "  sudo depmod -a"
echo "  sudo modprobe edgelink_spi"