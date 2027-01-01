# STM32 Firmware

## Structure

```
firmware/stm32/
├── Core/           # STM32CubeIDE generated core files (startup, linker, system)
├── App/            # Application logic
│   ├── include/    # Public headers
│   └── src/        # Application, device state, firmware core, telemetry queue
├── Drivers/        # Peripheral and protocol drivers
│   ├── sensor_if/      # Sensor interface abstraction
│   ├── bmp180/         # BMP180 driver
│   ├── adc/            # ADC driver
│   ├── gpio/           # GPIO driver
│   ├── spi_protocol/   # SPI protocol encode/decode
│   └── uart_log/       # UART diagnostic logging
├── Platform/       # Board and MCU configuration
│   ├── stm32_hal/      # HAL configuration
│   └── board_config/   # Pin mappings, clock config
├── RTOS/           # FreeRTOS integration
│   ├── tasks/          # Task definitions
│   └── queues/         # Queue definitions
├── Tests/          # Unit tests (host-runnable)
│   ├── unit/           # Firmware logic unit tests
│   └── host/           # Host-side test harness
└── README.md
```

`telemetry.h` defines the protocol-independent sample record. `telemetry_queue.c`
owns the fixed-capacity FIFO and its overflow count, `device_state.c` owns the
pure state transition rules, and `firmware_core.c` combines those pieces with
sample sequencing and sensor-error accounting. The board and BMP180 modules
remain responsible for hardware access.

## Build

Requires STM32CubeIDE or Arm GNU Toolchain with STM32CubeMX-generated project.

```bash
# From STM32CubeIDE: Import project and build
# Or from command line with generated Makefile:
make -C build
```

## Flash

```bash
# Using ST-LINK CLI (slow SWD clock + reset attach required)
st-flash --connect-under-reset --freq=100k write build/edgelink_firmware.bin 0x08000000

# Or using STM32CubeProgrammer
STM32_Programmer_CLI -c port=SWD -w build/edgelink_firmware.bin 0x08000000 -v
```

## Debug

Connect ST-LINK via USB and use:

- STM32CubeIDE debugger
- GDB with openocd: `openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c 'adapter speed 100'`

## Week 3 bring-up

The firmware initializes UART2 (115200 baud), the PA5 status LED, the PC13
user button, and I2C1 at 100 kHz on PB8/PB9. The optional BMP180 at address
0x77 is detected and its factory calibration coefficients are loaded. If it is
not connected, the firmware keeps running and reports/retries detection over
UART. With a sensor present it reports compensated temperature (0.1 C) and
pressure (Pa). The BMP180 does not measure humidity. No soldering or changes to
the SPI wiring are needed for this bring-up.

Run `scripts/run_unit_tests.sh` from the repository root to exercise the
host-side BMP180 detection, calibration loading, datasheet compensation, and
error paths.

## Week 4 sampling and interrupts

TIM2 schedules one BMP180 acquisition every 1000 ms from the 90 MHz APB1 timer
clock (prescaler 8999, then 10000 timer counts). Its interrupt only sets a
pending flag; sensor I2C reads and UART output remain in the main loop. If a
sample is still pending at the next timer tick, the missed-sample counter is
incremented. The PC13 user button uses both-edge EXTI; the interrupt records
events and the main loop debounces and reports stable state changes.

ADC is not enabled because no external analog input and safe voltage range are
currently confirmed. DMA is not used because the BMP180's short I2C transactions
have no demonstrated DMA benefit. Sample timing, jitter, and physical interrupt
behavior still require measurement on the NUCLEO-F446RE.

## Week 5 host-testable firmware core

The application still samples every 1000 ms and handles the button in the main
loop. Each successful BMP180 read is now copied into a protocol-independent
`TelemetryRecord`; sensor initialization/read failures move the device state to
`DEGRADED` and increment a saturating sensor-error counter. A successful retry
or sample returns the state to `RUNNING`.

The firmware queue holds 8 records in FIFO order. A full queue drops the newest
record, preserves older records, and increments a saturating overflow counter.
The queue/core use 104/120 bytes respectively on the STM32 ABI (the core includes
the queue). For the current ARM GCC build, `size` reports 7,192 bytes text,
4 bytes data, and 12,324 bytes BSS; the map is `build/edgelink_firmware.map`.
The core object is automatic storage in `main`, so its 120 bytes count toward
the main stack rather than BSS. The queue has no consumer until a later
protocol task is implemented, so it will fill after eight successful samples
and subsequent drops are expected and logged. No synchronization is required
yet because the current main loop is the sole owner; add synchronization when a
separate RTOS consumer is introduced.

The device states are `RESET`, `INITIALIZING`, `READY`, `RUNNING`, and
`DEGRADED`. The application path is:

| Current state | Event | Next state |
|---|---|---|
| RESET | boot | INITIALIZING |
| INITIALIZING | sensor initialized | READY |
| INITIALIZING | initialization failed | DEGRADED |
| READY | sampling starts | RUNNING |
| RUNNING | sample or initialization fails | DEGRADED |
| DEGRADED | retry succeeds or a sample succeeds | RUNNING |

Other events leave the state unchanged. Host tests cover transitions, queue
empty/full/wraparound behavior, overflow policy, and core recovery. Run
`scripts/run_unit_tests.sh` from the repository root; the firmware CMake build
also emits `build/edgelink_firmware.map` and a size report.
