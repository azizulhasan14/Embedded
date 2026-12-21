#!/bin/bash
# Collect logs from test run or system

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
OUTPUT_DIR="${1:-$REPO_ROOT/test-results/collected_$(date +%Y%m%d_%H%M%S)}"

echo "Collecting logs to: $OUTPUT_DIR"
mkdir -p "$OUTPUT_DIR"

# Raspberry Pi logs (run on Pi)
echo "=== Raspberry Pi Logs ==="
{
    echo "--- dmesg ---"
    dmesg -T | tail -200
    echo ""
    echo "--- journalctl (edgelink) ---"
    journalctl -u edgelinkd --no-pager -n 200 2>/dev/null || true
    echo ""
    echo "--- journalctl (kernel) ---"
    journalctl -k --no-pager -n 200 2>/dev/null || true
    echo ""
    echo "--- lsmod ---"
    lsmod | grep -i edgelink || true
    echo ""
    echo "--- /proc/interrupts ---"
    grep -i spi /proc/interrupts || true
    echo ""
    echo "--- /sys/bus/spi/devices/ ---"
    ls -la /sys/bus/spi/devices/ 2>/dev/null || true
    echo ""
    echo "--- /dev/edgelink* ---"
    ls -la /dev/edgelink* 2>/dev/null || true
} > "$OUTPUT_DIR/pi_logs.txt" 2>&1

# STM32 logs (via UART if available)
echo "=== STM32 Logs (UART) ==="
# This would require a serial connection script
# For now, just note the capability
echo "STM32 log collection requires serial connection script" > "$OUTPUT_DIR/stm32_logs.txt"

# Test results if available
if [[ -d "$REPO_ROOT/test-results" ]]; then
    echo "=== Copying test results ==="
    cp -r "$REPO_ROOT/test-results" "$OUTPUT_DIR/" 2>/dev/null || true
fi

# Create summary
{
    echo "Log Collection Summary"
    echo "====================="
    echo "Date: $(date)"
    echo "Host: $(hostname)"
    echo "Kernel: $(uname -r)"
    echo "Output: $OUTPUT_DIR"
} > "$OUTPUT_DIR/SUMMARY.txt"

echo "Logs collected to: $OUTPUT_DIR"
ls -la "$OUTPUT_DIR"