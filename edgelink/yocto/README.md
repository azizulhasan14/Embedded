# Yocto Layer: meta-edgelink

## Structure

```
yocto/
└── meta-edgelink/
    ├── conf/
    │   └── layer.conf
    ├── recipes-kernel/
    │   └── edgelink-driver/
    │       ├── edgelink-driver_%.bbappend
    │       └── files/
    │           └── edgelink-mcu.dtbo
    ├── recipes-core/
    │   └── edgelink-daemon/
    │       ├── edgelink-daemon_%.bb
    │       └── files/
    │           ├── edgelinkd.service
    │           └── edgelinkd.conf
    ├── recipes-bsp/
    │   └── edgelink-firmware/
    │       └── edgelink-firmware_%.bb
    └── README.md
```

## Usage

Add to your `bblayers.conf`:

```bash
BBLAYERS += " ${TOPDIR}/../edgelink/yocto/meta-edgelink "
```

Add packages to your image:

```bash
IMAGE_INSTALL:append = " edgelink-daemon edgelink-driver "
```

Or create a custom image recipe that includes the packages.

## Build

```bash
# From Yocto build directory
bitbake edgelink-daemon
bitbake edgelink-driver
bitbake core-image-minimal  # or your custom image
```

## Device Tree

The kernel recipe should include the Device Tree overlay, or deploy it separately and load via `config.txt`.

## Firmware

The firmware recipe packages the pre-built `.bin` for deployment to the STM32 via the Raspberry Pi (e.g., using a systemd oneshot service on first boot).