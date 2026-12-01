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
│   ├── bme280/         # BME280 driver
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