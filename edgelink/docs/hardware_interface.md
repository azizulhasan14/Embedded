# Hardware Interface Specification

## Overview

This document defines the hardware interfaces between the STM32F446RE microcontroller (NUCLEO-F446RE board) and the Raspberry Pi 4 host for the EdgeLink platform.

## Hardware Platforms

### STM32 NUCLEO-F446RE

**Board**: NUCLEO-F446RE  
**MCU**: STM32F446RET6 (64-pin LQFP)  
**Package**: LQFP64  
**Core**: ARM Cortex-M4 with FPU and DSP  
**Max Frequency**: 180 MHz

### Raspberry Pi 4 Model B

**SoC**: Broadcom BCM2711  
**CPU**: Quad-core Cortex-A72 @ 1.5 GHz  
**SPI**: SPI0 (primary), 12.5 MHz max clock  
**GPIO**: 40-pin header, 3.3V logic only

---

## SPI Interface (SPI0 master → SPI2 slave)

### Pin Mapping

| Function | STM32 Pin | STM32 Signal | Nucleo CN10 | Pi Pin | Pi Signal |
|----------|-----------|--------------|-------------|--------|-----------|
| SPI2 NSS | PB12 | SPI2_NSS | Pin 16 | 24 | GPIO8 (CE0_N) |
| SPI2 SCK | PB13 | SPI2_SCK | Pin 30 | 23 | GPIO11 (SCLK) |
| SPI2 MISO | PB14 | SPI2_MISO | Pin 28 | 21 | GPIO9 (MISO) |
| SPI2 MOSI | PB15 | SPI2_MOSI | Pin 26 | 19 | GPIO10 (MOSI) |

### SPI Electrical Characteristics

- **Mode**: 0 (CPOL=0, CPHA=0)
- **Bit Order**: MSB first
- **Word Size**: 8 bits
- **Max Clock**: 10 MHz (operational target), 12.5 MHz theoretical max
- **Transfer Size**: 64 bytes fixed frame
- **Chip Select**: Active low, hardware NSS or GPIO-controlled

### SPI Timing Notes

1. Raspberry Pi 4 SPI controller generates SCLK and drives CE0
2. STM32 SPI2 operates in slave/target mode
3. Full-duplex operation: simultaneous transmit and receive
4. Fixed 64-byte frame ensures predictable DMA configuration

---

## DATA_READY Interface

### Signal Description

The DATA_READY signal indicates that the STM32 has staged a response frame in its transmit buffer and is ready for the host to read it.

### Pin Mapping

| Direction | STM32 Pin | STM32 Signal | Nucleo CN10 | Pi Pin | Pi Signal |
|-----------|-----------|--------------|-------------|--------|-----------|
| STM32 → Pi | PC7 | GPIO output | Pin 19 | 11 | GPIO17 |

### Electrical Characteristics

- **Type**: Active-high, level-held (not pulsed)
- **Polarity**: High = data ready, Low = no data ready
- **STM32 Configuration**: PC7 configured as GPIO output, not SPI alternate function
- **Pi Configuration**: GPIO17 configured as input, IRQ on rising edge or level-high

### Timing Semantics

1. STM32 asserts DATA_READY after preparing TX buffer contents
2. Pi detects DATA_READY and initiates SPI transfer
3. After SPI transfer completes, STM32 processes host request
4. DATA_READY deasserts only after pending frame(s) consumed/acknowledged

---

## I2C Interface (STM32 I2C1 → BMP180 Sensor)

### Pin Mapping

| Function | STM32 Pin | STM32 Signal | Nucleo CN10 | Sensor Pin |
|----------|-----------|--------------|-------------|------------|
| I2C1 SCL | PB8 | I2C1_SCL | Pin 3 | SCL |
| I2C1 SDA | PB9 | I2C1_SDA | Pin 5 | SDA |

### I2C Electrical Characteristics

- **Speed Mode**: Standard-mode (100 kHz) initially, Fast-mode (400 kHz) possible
- **Voltage**: 3.3 V
- **Pull-ups**: External or via I2C sensor breakout board
- **Sensor**: Bosch BMP180 barometric pressure and temperature sensor
- **Address**: Fixed 7-bit address 0x77

### Sensor Power

- **VCC**: Nucleo 3V3 pin only if the BMP180 breakout/module supports 3.3 V
- **GND**: Nucleo ground pin
- Note: Verify sensor supports 3.3 V operation

---

## UART Interface (STM32 USART2 → ST-LINK VCP)

### Pin Mapping

| Function | STM32 Pin | STM32 Signal | Nucleo CN10 | Pi/Host Use |
|----------|-----------|--------------|-------------|-------------|
| USART2 TX | PA2 | USART2_TX | routed via SB13/SB62 | Debug console |
| USART2 RX | PA3 | USART2_RX | routed via SB14/SB63 | Debug console |

### Default Solder Bridge Configuration

The NUCLEO-F446RE has default solder bridges routing USART2 to the on-board ST-LINK VCP:

| Bridge | Signal | Default State |
|--------|--------|---------------|
| SB13 | TX (PA2) | Connected |
| SB14 | RX (PA3) | Connected |
| SB62 | TX via MCU | Connected |
| SB63 | RX via MCU | Connected |

### Usage

- Connect Nucleo USB to host computer
- STM32 UART appears as `/dev/ttyACM*` on Linux hosts
- Use for boot logs, debug output, diagnostics

---

## GPIO Summary

| STM32 Pin | Signal | Function | Notes |
|-----------|--------|----------|-------|
| PA5 | GPIO | User LED LD2 | Arduino D13, active-high |
| PC13 | GPIO | User Button B1 | Active-low, no pull-up |
| PC7 | GPIO | DATA_READY | Output to Pi GPIO17 |
| PB8 | I2C1_SCL | I2C Clock | To BMP180 |
| PB9 | I2C1_SDA | I2C Data | To BMP180 |
| PB12 | SPI2_NSS | Chip Select | Input for slave mode |
| PB13 | SPI2_SCK | Clock | Input for slave mode |
| PB14 | SPI2_MISO | Master In | Output for slave mode |
| PB15 | SPI2_MOSI | Master Out | Input for slave mode |

---

## Reserved/Special Pins

| Pin | Reason for Reservation |
|-----|------------------------|
| PA5 | Connected to User LED LD2 - avoid using for SPI signals |
| PA13, PA14 | SWD interface (NRST, SWCLK, SWDIO) - debug only |
| PC14, PC15 | OSC32_IO - 32.768 kHz crystal pins (may be unused) |

---

## Wiring Guide

### Connection Order

1. **Power independently first**
   - Power Raspberry Pi via USB-C
   - Power NUCLEO via USB (ST-LINK)
   - Verify both boot independently

2. **Connect GND first**
   - Pi Pin 6 (GND) → Nucleo CN10 Pin 20 (GND)
   - Verify continuity with multimeter

3. **Connect SPI signals (boards powered OFF)**
   - Pi Pin 23 (SCLK) → Nucleo Pin 30 (PB13)
   - Pi Pin 19 (MOSI) → Nucleo Pin 26 (PB15)
   - Pi Pin 21 (MISO) → Nucleo Pin 28 (PB14)
   - Pi Pin 24 (CE0) → Nucleo Pin 16 (PB12)

4. **Connect DATA_READY**
   - Pi Pin 11 (GPIO17) → Nucleo Pin 19 (PC7)
   - Verify PC7 is configured as GPIO output, not SPI alternate function

5. **Optional: Connect BMP180 I2C sensor**
   - BMP180 module VCC/VIN → Nucleo 3V3 only if the module supports 3.3 V
   - BMP180 GND → Nucleo GND
   - BMP180 SCL → Nucleo Pin 3 (PB8)
   - BMP180 SDA → Nucleo Pin 5 (PB9)

---

## Raspberry Pi 4 Pin Definitions

### SPI0 Interface (Physical Pins)

| Physical Pin | GPIO | Function | Notes |
|--------------|------|----------|-------|
| 3 | GPIO2 | SDA1 (I2C-1) | Alternative I2C |
| 5 | GPIO3 | SCL1 (I2C-1) | Alternative I2C |
| 11 | GPIO17 | DATA_READY | Input from STM32 |
| 19 | GPIO10 | SPI0_MOSI | Pi → STM32 |
| 21 | GPIO9 | SPI0_MISO | STM32 → Pi |
| 23 | GPIO11 | SPI0_SCLK | Clock master |
| 24 | GPIO8 | SPI0_CE0_N | Chip select 0 |
| 26 | GPIO7 | SPI0_CE1_N | Chip select 1 (unused) |

### Power Rails (Physical Pins)

| Pin | Signal | Voltage | Caution |
|-----|--------|---------|---------|
| 1, 17 | 3V3 | 3.3V | Do not exceed current limits |
| 2, 4 | 5V | 5V | DO NOT connect to any GPIO |
| 6, 9, 14, 20, 25, 30, 34, 39 | GND | Ground | Multiple ground pins available |

---

## Pi Configuration

### Enable SPI Interface

Add to `/boot/firmware/config.txt`:

```
dtparam=spi=on
```

### Enable GPIO for DATA_READY

The DATA_READY GPIO17 is automatically available. No special configuration required beyond ensuring it's not used by another peripheral.

### Device Tree Overlay

See `linux/device-tree/edgelink-mcu.dtsi` for the complete Device Tree overlay configuration.

---

## Verification Checklist

Before powering connected boards:

- [ ] Confirm NUCLEO-F446RE board revision from silkscreen
- [ ] Confirm MCU marking: STM32F446RET6
- [ ] Photograph board (top and bottom)
- [ ] Verify solder bridge state (SB13/SB14/SB62/SB63)
- [ ] Verify Nucleo power LED is on when USB connected
- [ ] Verify ST-LINK VCP enumerates (`ls /dev/ttyACM*`)
- [ ] Verify ground continuity between Pi and Nucleo
- [ ] Verify SPI2 pin mapping in STM32CubeMX
- [ ] Verify DATA_READY pin (PC7) is GPIO output, not SPI alternate function
- [ ] Document final CubeMX .ioc file in repository

---

## Electrical Rules Summary

1. **Voltage Compatibility**: All signals use 3.3V logic
2. **No 5V Connections**: Raspberry Pi GPIOs are **not 5V tolerant**
3. **Common Ground**: Establish common ground between Pi and Nucleo
4. **Logic Levels**: STM32 F446 I/O range is 1.7–3.6V; verify Nucleo I/O voltage
5. **SPI Signal Direction**: 
   - Pi MOSI (pin 19) → STM32 MOSI (PB15)
   - STM32 MISO (PB14) → Pi MISO (pin 21)
   - Pi SCLK (pin 23) → STM32 SCK (PB13)
   - Pi CE0 (pin 24) → STM32 NSS (PB12)
6. **DATA_READY**: Must verify electrical levels and polarity
7. **SPI Clock**: Start conservatively (1-2 MHz), increase after validation

---

## Reference Documentation

1. ST UM1724 - STM32 Nucleo-64 boards (MB1136) user manual
2. ST DS10693 - STM32F446xC/E datasheet
3. STM32F446 Reference Manual (RM0394)
4. Raspberry Pi 4 Model B Datassheet
5. Raspberry Pi 40-pin Header GPIO Map