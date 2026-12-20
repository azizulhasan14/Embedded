# Board Identification Sheet

## NUCLEO-F446RE

### Board Information
- **Board Model**: NUCLEO-F446RE
- **MCU Part Number**: STM32F446RET6
- **Board Revision**: MB1136 (verify against physical board marking)
- **MCU Package**: LQFP64

### Physical Board Markings
| Marking | Value |
|---------|-------|
| Top silkscreen | NUCLEO-F446RE |
| MCU marking | STM32F446RET6 |
| PCB revision | MB1136 (from ST documentation) |

### MCU Capabilities (STM32F446RET6)
| Feature | Specification |
|---------|---------------|
| Core | ARM Cortex-M4 with FPU and DSP |
| Max CPU Frequency | 180 MHz |
| Flash Memory | 512 KB |
| SRAM | 128 KB |
| ADC | 3 × 12-bit, up to 2.4 MSPS |
| DAC | None |
| UART | 6 |
| SPI | 3 (SPI1, SPI2, SPI3) |
| I2C | 3 |
| Timers | 14 general-purpose/advance-control |
| USB | 1 × FS device-only |
| CAN | 2 |

### On-Board Peripherals
| Peripheral | Pin | Function |
|-------------|-----|----------|
| ST-LINK/V2-1 | Integrated | Debug probe, virtual COM port |
| User LED LD2 | PA5 (Arduino D13) | Active-high, connected to VDD via 330Ω resistor |
| User Button B1 | PC13 | Active-low, no pull-up |
| USART2 | PA2/PA3 | Virtual COM port (ST-LINK VCP) |

### Power Supply
- **Input**: USB via ST-LINK (5V)
- **VDD**: 3.3V (regulated)
- **I/O Level**: 3.3V (not 5V tolerant)

### Solder Bridge Configuration (Default)
The NUCLEO-F446RE has solder bridges SB13/SB14/SB62/SB63 routing USART2 to the virtual COM port.
- SB13: Connected (TX)
- SB14: Connected (RX)
- SB62: Connected
- SB63: Connected

**Verify before changing**: Check actual solder bridge state with magnifying glass before modification.

### Morpho Connector Pin Summary (CN10 - 2x38)
Critical pins for EdgeLink:

| Morpho Pin | STM32 Pin | Signal | Function |
|------------|-----------|--------|----------|
| 3 | PB8 | I2C1_SCL | Sensor clock |
| 5 | PB9 | I2C1_SDA | Sensor data |
| 16 | PB12 | SPI2_NSS | Chip select (CE0) |
| 19 | PC7 | GPIO output | DATA_READY |
| 20 | GND | Ground | Common reference |
| 26 | PB15 | SPI2_MOSI | Master out slave in |
| 28 | PB14 | SPI2_MISO | Master in slave out |
| 30 | PB13 | SPI2_SCK | Serial clock |

### Arduino Uno V3 Connector Pin Mapping
| Arduino Pin | STM32 Pin | Signal |
|-------------|-----------|--------|
| D0 | PA0 | GPIO |
| D1 | PA1 | GPIO |
| D2 | PA4 | GPIO |
| D3 | PB0 | GPIO |
| D4 | PB1 | GPIO |
| D5 | PB2 | GPIO |
| D6 | PB10 | GPIO |
| D7 | PB11 | GPIO |
| D8 | PB13 | SPI2_SCK (NOT recommended - conflicts with LED) |
| D9 | PC7 | GPIO (DATA_READY) |
| D10 | PB14 | SPI2_MISO |
| D11 | PB15 | SPI2_MOSI |
| D12 | PB12 | SPI2_NSS |
| D13 | PA5 | User LED LD2 |
| A0 | PA1 | GPIO |
| A1 | PA0 | GPIO |
| RESET | NRST | Reset |

### Reserved/Unavailable Pins
- **PA5**: Connected to User LED LD2. Do not use for SPI clock.
- **PA13, PA14**: SWD interface (debug only)
- **PC13, PC14, PC15**: On-board crystal pins or user button

---

## Raspberry Pi 4 Model B

### System Information
- **Model**: Raspberry Pi 4 Model B
- **SoC**: BCM2711
- **CPU**: Quad-core Cortex-A72 @ 1.5 GHz

### GPIO Header (40-pin)
Critical pins for EdgeLink:

| Physical Pin | GPIO | Function | Notes |
|--------------|------|----------|-------|
| 6 | GND | Ground | Common ground reference |
| 11 | GPIO17 | SPI0 input | DATA_READY input |
| 19 | GPIO10 | SPI0_MOSI | Pi to STM32 |
| 21 | GPIO9 | SPI0_MISO | STM32 to Pi |
| 23 | GPIO11 | SPI0_SCLK | Clock master |
| 24 | GPIO8 | SPI0_CE0_N | Chip select 0 |

### Power Rails
| Pin | Signal | Voltage | Notes |
|-----|--------|---------|-------|
| 1, 17 | 3V3 | 3.3V | Do not use for sensors requiring 5V |
| 3, 5 | SDA1, SCL1 | 3.3V | I2C-1 (alternative) |
| 6, 9, 14, 20, 25, 30, 34, 39 | GND | Ground | Multiple ground pins |
| 2, 4 | 5V | 5V | DO NOT connect to any GPIO |

### SPI Interface
- **Interface**: SPI0 (primary)
- **Controller**: BCM2835 SPI controller
- **Mode**: 0 (CPOL=0, CPHA=0)
- **Max Speed**: Up to 12.5 MHz (practical limit ~10 MHz)

---

## Wiring Verification Checklist

Before powering connected boards:

- [ ] Confirm NUCLEO-F446RE board revision from silkscreen
- [ ] Confirm MCU marking: STM32F446RET6
- [ ] Photograph board (top and bottom)
- [ ] Verify solder bridge state (SB13/SB14/SB62/SB63)
- [ ] Verify Nucleo power LED is on when USB connected
- [ ] Verify ST-LINK VCP enumerates (check /dev/ttyACM* on Pi)
- [ ] Verify ground continuity between Pi and Nucleo
- [ ] Verify SPI2 pin mapping in STM32CubeMX
- [ ] Verify DATA_READY pin (PC7) is GPIO output, not SPI2 alternate function
- [ ] Document final CubeMX .ioc file in repository

---

## Reference Documentation
1. ST UM1724 - STM32 Nucleo-64 boards (MB1136) user manual
2. ST DS10693 - STM32F446xC/E datasheet
3. STM32F446 Reference Manual (RM0394)
4. Raspberry Pi 4 Model B Datasheet
5. Raspberry Pi 40-pin Header GPIO Map