# STM32 Firmware

## Structure

```
firmware/stm32/
├── Core/           # STM32CubeIDE generated core files (startup, linker, system)
├── App/            # Application logic
│   ├── include/    # Public headers
│   └── src/        # Application source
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

## Build

Requires STM32CubeIDE or Arm GNU Toolchain with STM32CubeMX-generated project.

```bash
# From STM32CubeIDE: Import project and build
# Or from command line with generated Makefile:
make -C build
```

## Flash

```bash
# Using ST-LINK CLI
st-flash write build/edgelink_firmware.bin 0x08000000

# Or using STM32CubeProgrammer
STM32_Programmer_CLI -c port=SWD -w build/edgelink_firmware.bin 0x08000000 -v
```

## Debug

Connect ST-LINK via USB and use:

- STM32CubeIDE debugger
- GDB with openocd: `openocd -f interface/stlink.cfg -f target/stm32f4x.cfg`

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
