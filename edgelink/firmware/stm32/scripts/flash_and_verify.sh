#!/usr/bin/env bash
# Flash edgelink_firmware.bin to the STM32 over an OpenOCD/ST-Link host, then
# prove it landed (md5 readback) and runs (clock locked + UART output).
#
# Usage: ./flash_and_verify.sh [path/to/edgelink_firmware.bin]
#   PI=user@host    machine with the ST-Link attached (default azizulhasan@10.0.0.103)
#   SSH_PASS=...    use sshpass with this password (otherwise ssh keys/config)
set -euo pipefail

PI=${PI:-azizulhasan@10.0.0.103}
HERE=$(cd "$(dirname "$0")" && pwd)
BIN=${1:-$HERE/../build/edgelink_firmware.bin}
REMOTE_BIN=/tmp/edgelink_firmware.bin
REMOTE_DUMP=/tmp/edgelink_firmware.readback.bin

[[ -f $BIN ]] || { echo "no image at $BIN (build first: make -C \"$HERE/../build\")"; exit 1; }

if [[ -n ${SSH_PASS:-} ]]; then
    ssh_cmd() { sshpass -p "$SSH_PASS" ssh -o StrictHostKeyChecking=accept-new "$@"; }
    scp_cmd() { sshpass -p "$SSH_PASS" scp -o StrictHostKeyChecking=accept-new "$@"; }
else
    ssh_cmd() { ssh -o StrictHostKeyChecking=accept-new "$@"; }
    scp_cmd() { scp -o StrictHostKeyChecking=accept-new "$@"; }
fi

# One -c per command: OpenOCD skips the rest of a "a; b; c" string after a
# reset, which silently drops reg/mdw reads and even flash writes.
ocd() {
    local cmd="openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c 'adapter speed 100' -c 'reset_config srst_only srst_nogate connect_assert_srst'" arg
    for arg in "$@"; do cmd+=" -c '$arg'"; done
    ssh_cmd "$PI" "$cmd" 2>&1   # OpenOCD logs to stderr
}

size=$(stat -c %s "$BIN")
local_md5=$(md5sum "$BIN" | cut -d' ' -f1)
echo "image: $BIN ($size bytes, md5 $local_md5)"

echo "==> copy to $PI"
scp_cmd "$BIN" "$PI:$REMOTE_BIN" >/dev/null

echo "==> flash"
if flash=$(ocd init 'reset halt' "flash write_image erase $REMOTE_BIN 0x08000000" 'reset run' shutdown); then
    :
else
    status=$?
    echo "FAIL: OpenOCD flash command failed (exit $status)"
    echo "$flash"
    exit "$status"
fi
if ! grep -q 'wrote' <<<"$flash"; then
    echo "FAIL: OpenOCD did not report a flash write"; echo "$flash"; exit 1
fi
echo "ok: $(grep 'wrote' <<<"$flash" | head -1)"

echo "==> verify flash contents"
remote_md5=$(ocd init 'reset halt' "dump_image $REMOTE_DUMP 0x08000000 $size" shutdown >/dev/null \
    && ssh_cmd "$PI" "md5sum $REMOTE_DUMP | cut -d' ' -f1")
if [[ $remote_md5 != "$local_md5" ]]; then
    echo "FAIL: flash md5 $remote_md5 != image md5 $local_md5"; exit 1
fi
echo "ok: flash md5 $remote_md5"

echo "==> verify it is running (core resumed, HSE+PLL locked)"
# reset run before shutdown: a bare halt leaves the core stopped and the board silent.
state=$(ocd init 'reset run' 'sleep 1000' halt 'reg pc' 'mdw 0x40023800 1' 'reset run' shutdown)
pc=$(sed -n 's/^pc (\/32): 0x\([0-9a-fA-F]*\).*/\1/p' <<<"$state" | head -1)
cr=$(sed -n 's/^0x40023800: \([0-9a-fA-F]*\).*/\1/p' <<<"$state" | head -1)
pc_val=$((16#${pc:-0}))
cr_val=$((16#${cr:-0}))
if (( pc_val < 0x08000000 || pc_val >= 0x08001000 )); then
    echo "FAIL: pc 0x$pc outside application flash"; echo "$state"; exit 1
fi
# HSEON/HSERDY (0x30000) and PLLON/PLLRDY (0x3000000)
if (( (cr_val & 0x03030000) != 0x03030000 )); then
    echo "FAIL: RCC->CR 0x$cr (HSE/PLL not locked)"; echo "$state"; exit 1
fi
echo "ok: pc 0x$pc, RCC->CR 0x$cr"

echo "==> verify UART on /dev/ttyACM0"
uart=$(ssh_cmd "$PI" "old=\$(stty -F /dev/ttyACM0 -g) && trap 'stty -F /dev/ttyACM0 \"\$old\"' EXIT && stty -F /dev/ttyACM0 115200 raw -echo && timeout 3 cat /dev/ttyACM0" 2>/dev/null || true)
if ! grep -q 'BMP180 temperature' <<<"$uart"; then
    echo "FAIL: no 'BMP180 temperature' on /dev/ttyACM0"; echo "$uart"; exit 1
fi
echo "ok: UART: $(head -1 <<<"$uart")"

echo "PASS: image flashed, verified and running"
