# Userspace Daemon and CLI

## Structure

```
userspace/
├── daemon/         # Main daemon (edgelinkd)
│   ├── include/
│   │   ├── edgelink_device.h
│   │   ├── edgelink_config.h
│   │   └── edgelink_log.h
│   ├── src/
│   │   ├── main.c
│   │   ├── device_io.c
│   │   ├── command_handler.c
│   │   ├── telemetry.c
│   │   ├── config.c
│   │   ├── logging.c
│   │   └── network_publisher.c
│   ├── CMakeLists.txt
│   └── edgelinkd.service
├── cli/            # Optional CLI tool for manual testing
│   └── edgelinkctl.c
└── README.md
```

## Build

```bash
cd daemon
mkdir build && cd build
cmake ..
make
```

## Run

```bash
# Direct execution
sudo ./edgelinkd

# As systemd service
sudo cp edgelinkd.service /etc/systemd/system/
sudo systemctl daemon-reload
sudo systemctl enable edgelinkd
sudo systemctl start edgelinkd
```

## Configuration

Edit `/etc/edgelink/edgelinkd.conf`:
```ini
[device]
path = /dev/edgelink0

[network]
transport = tcp
host = 127.0.0.1
port = 5000

[logging]
level = info
```

## Network Transport

Version 1 uses TCP for telemetry forwarding. MQTT is a planned extension.