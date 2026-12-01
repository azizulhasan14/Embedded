# Linux Kernel Driver

## Structure

```
linux/
├── driver/         # SPI protocol driver source
│   ├── edgelink_spi.c
│   ├── edgelink_spi.h
│   ├── Makefile
│   └── Kconfig
├── device-tree/    # Device Tree overlay and binding
│   ├── edgelink-mcu.dtsi
│   └── edgelink-mcu.yaml
├── uapi/           # Userspace API headers
│   └── linux/edgelink.h
├── tests/          # Kernel tests (KUnit)
│   └── test_edgelink.c
└── README.md
```

## Build

Requires Raspberry Pi kernel headers matching the running kernel.

```bash
# On Raspberry Pi
cd driver
make KERNEL_SRC=/lib/modules/$(uname -r)/build
```

## Install

```bash
# Load driver
sudo insmod edgelink_spi.ko

# Apply Device Tree overlay (if using overlay)
sudo dtoverlay edgelink-mcu

# Or reboot after adding to /boot/firmware/config.txt
```

## Device Node

Creates `/dev/edgelink0` for userspace access.

## API

See `uapi/linux/edgelink.h` for ioctl definitions and `docs/userspace_api.md` for usage.