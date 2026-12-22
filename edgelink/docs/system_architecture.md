# System Architecture

## Overview

EdgeLink is a small hardware-management platform demonstrating the integration of an STM32 microcontroller with a Linux host (Raspberry Pi 4) over SPI.

```
┌─────────────────────────────────────────────────────────────────┐
│                        PHYSICAL INPUTS                           │
│              I2C Sensor (BMP180) / ADC / GPIO                    │
└──────────────────────────┬──────────────────────────────────────┘
                           │
                           ▼
┌─────────────────────────────────────────────────────────────────┐
│                         STM32 NUCLEO-F446RE                      │
│  ┌─────────────┐    ┌──────────────────────┐    ┌────────────┐  │
│  │   Sensor    │───▶│  Acquisition /       │───▶│  FreeRTOS  │  │
│  │  Drivers    │    │  Processing          │    │  Tasks /   │  │
│  │  I2C / ADC  │    │  Timers / DMA        │    │  Queues    │  │
│  └─────────────┘    └──────────────────────┘    └─────┬──────┘  │
│                                                        │          │
│                                         ┌──────────────▼──────┐  │
│                                         │  Protocol / SPI     │  │
│                                         │  Target (Slave)     │  │
│                                         │  Frame Buffers/CRC  │  │
│                                         └──────────┬──────────┘  │
└───────────────────────────────────────────────────│──────────────┘
                                                    │ SPI + DATA_READY
                                                    ▼
┌─────────────────────────────────────────────────────────────────┐
│                       RASPBERRY PI 4                             │
│  ┌──────────────────┐    ┌──────────────────────────────────┐   │
│  │ Linux SPI        │───▶│ EdgeLink SPI Protocol Driver     │   │
│  │ Controller       │    │ (struct spi_driver)              │   │
│  │ (spi-bcm2835)    │    │  - SPI transfers                 │   │
│  └──────────────────┘    │  - DATA_READY IRQ                │   │
│                          │  - Frame validation              │   │
│                          │  - Kernel RX/TX queues           │   │
│                          │  - /dev/edgelink0 (misc device)  │   │
│                          └──────────────┬───────────────────┘   │
│                                         │                        │
│                          ┌──────────────▼───────────────────┐   │
│                          │ C Userspace Daemon (edgelinkd)   │   │
│                          │  - Device lifecycle              │   │
│                          │  - Configuration                 │   │
│                          │  - Telemetry forwarding (TCP)    │   │
│                          │  - systemd service               │   │
│                          └──────────────┬───────────────────┘   │
└─────────────────────────────────────────│────────────────────────┘
                                          │
                                          ▼
┌─────────────────────────────────────────────────────────────────┐
│              TELEMETRY / TEST / MONITORING                       │
│         TCP/IP / MQTT / Python pytest / Reports                  │
└─────────────────────────────────────────────────────────────────┘
```

## Component Responsibilities

| Component             | Owns                                                                           | Must Not Own                                   |
| --------------------- | ------------------------------------------------------------------------------ | ---------------------------------------------- |
| Sensor Driver (STM32) | I2C/ADC operations, sensor errors                                              | Network transport, Linux data structures       |
| Acquisition Module    | Sampling timing, conversion, validation, timestamping                          | SPI framing details                            |
| Firmware Application  | Device state, configuration, health counters, scheduling                       | Pi-specific kernel API                         |
| SPI Protocol Module   | Frame encode/decode, CRC, sequence, message types                              | Sensor-specific acquisition policy             |
| Linux SPI Driver      | SPI transactions, IRQ handling, frame validation, kernel queues, userspace ABI | Sensor algorithms, dashboard logic             |
| C Daemon              | Device lifecycle, configuration, telemetry forwarding, service-level recovery  | Direct register-level MCU access               |
| Python HIL Framework  | Test orchestration, stimulus, assertions, reports, failure capture             | Production protocol behavior hidden from tests |

## Design Principles

1. **Hardware abstraction**: Keep hardware access behind driver interfaces
2. **Protocol independence**: Wire protocol independent of STM32 HAL and Linux kernel structures
3. **Explicit types**: Use fixed-width integer types in protocol definitions
4. **Explicit endianness**: Define byte order explicitly (little-endian)
5. **No struct-as-wire-format**: Do not use compiler-dependent C struct layout as wire format
6. **Buffer ownership**: Do not share mutable buffers between tasks without ownership/sync rule
7. **IRQ safety**: Do not perform sleepable SPI transfers in hard interrupt handler
8. **Fault isolation**: Do not let one sensor failure crash entire firmware
9. **Observability**: Make error counters and recovery state observable
10. **Negative testing**: Test malformed/unexpected inputs, not only nominal traffic
11. **Scope control**: Keep core project small; treat extensions as optional
12. **Measure first**: Measure performance before claiming improvements

## Data Flow

### Telemetry Path (Periodic)

1. Sensor task acquires reading via I2C (timer-triggered)
2. Processing task validates, converts, timestamps
3. Telemetry record queued to protocol task
4. Protocol task frames as TELEMETRY message, computes CRC
5. Protocol task stages frame in SPI TX buffer, asserts DATA_READY
6. Pi driver IRQ fires, initiates SPI transfer
7. Pi driver validates frame, enqueues to kernel RX queue
8. Daemon `read()` returns telemetry record
9. Daemon forwards via TCP to monitoring endpoint

### Command Path (Host-Initiated)

1. Daemon `write()` command frame (SET_CONFIG, GET_STATUS, etc.)
2. Pi driver sends frame via SPI (host polls with HOST_NOP or command)
3. STM32 receives frame in SPI RX buffer (DMA or interrupt)
4. Protocol task validates frame (CRC, sequence, type, length)
5. If valid: processes command, prepares response (ACK/NACK/data)
6. Response staged in SPI TX buffer, DATA_READY asserted
7. Next SPI transfer clocks out response

## State Machines

### Firmware States

```
RESET → INITIALIZING → READY ↔ RUNNING ↔ DEGRADED → RESET
                    ↓
              (init failed)
```

### Driver States

```
UNINITIALIZED → PROBED → ONLINE ↔ RECOVERING → OFFLINE → REMOVING
```

## Concurrency Model

### STM32 (FreeRTOS)

- **ISR**: Minimal - buffer management, task notification
- **Tasks**: Sensor, Processing, Protocol, Diagnostic, Communication
- **Sync**: Queues, direct task notifications, mutexes for shared config
- **Watchdog**: Independent task feeds; hung task cannot be hidden

### Linux Driver

- **Hard IRQ**: Acknowledge DATA_READY, schedule work
- **Threaded IRQ/Workqueue**: SPI transfers (sleepable)
- **Userspace context**: read/write/poll/ioctl
- **Locks**: Mutex for queue/state, spinlock for IRQ-shared counters
- **Wait queues**: For `poll()` and blocking `read()`

## Error Handling

| Layer       | Strategy                                                            |
| ----------- | ------------------------------------------------------------------- |
| Sensor      | Return error codes; mark sensor unavailable; continue other sensors |
| Acquisition | Count missed/late samples; bounded retry                            |
| Protocol    | Validate every field; reject invalid frames; count errors           |
| Driver      | Validate before queue; drop policy on full queue; count drops       |
| Daemon      | Handle EINTR/EAGAIN/POLLHUP; reconnect on device loss               |
| Network     | Bound queue; reconnect with backoff; independent of acquisition     |

## Security Considerations (Version 1)

- No authentication/encryption on SPI (physical access assumed)
- No secure boot (development platform)
- Daemon runs with minimal privileges (capabilities, not root)
- Input validation at all boundaries (driver, daemon, protocol)

## Future Extensions

- MQTT transport for telemetry
- Additional sensors (accelerometer, ADC inputs)
- Yocto-based deployable image
- Secure firmware update
- Multi-device support
