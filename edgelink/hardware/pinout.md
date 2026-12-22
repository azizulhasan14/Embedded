# Hardware Pinout

## NUCLEO-F446RE (STM32F446RET6) - ST Morpho CN10 Connector

| Function | STM32 Signal | CN10 Pin | Notes |
|----------|--------------|----------|-------|
| SPI2 NSS | PB12 | 16 | Pi SPI0 CE0 |
| SPI2 SCK | PB13 | 30 | Pi SPI0 SCLK |
| SPI2 MISO | PB14 | 28 | STM32 → Pi |
| SPI2 MOSI | PB15 | 26 | Pi → STM32 |
| DATA_READY | PC7 | 19 | STM32 → Pi GPIO17 |
| I2C1 SCL | PB8 | 3 | BMP180 SCL |
| I2C1 SDA | PB9 | 5 | BMP180 SDA |
| USART2 TX | PA2 | - | ST-LINK VCP (default) |
| USART2 RX | PA3 | - | ST-LINK VCP (default) |
| User LED | PA5 | D13 | Arduino header - NOT used for SPI |
| User Button | PC13 | - | On-board button |
| GND | - | 20 | Common ground |
| 3V3 | - | - | Sensor VCC (if 3.3V compatible) |

## Raspberry Pi 4 - 40-pin Header

| Physical Pin | Signal | Connection | Direction |
|-------------|--------|------------|-----------|
| 19 | GPIO10 / SPI0_MOSI | CN10 pin 26 (PB15) | Pi → STM32 |
| 21 | GPIO9 / SPI0_MISO | CN10 pin 28 (PB14) | STM32 → Pi |
| 23 | GPIO11 / SPI0_SCLK | CN10 pin 30 (PB13) | Pi → STM32 |
| 24 | GPIO8 / SPI0_CE0_N | CN10 pin 16 (PB12) | Pi → STM32 |
| 11 | GPIO17 | CN10 pin 19 (PC7) | STM32 → Pi (DATA_READY) |
| 6 | GND | CN10 pin 20 | Common ground |

## Wiring Diagram

```
Raspberry Pi 4                    NUCLEO-F446RE (CN10)
┌─────────────────┐               ┌─────────────────┐
│  Pin 19 (MOSI)  │───────────────│  Pin 26 (PB15)  │
│  Pin 21 (MISO)  │───────────────│  Pin 28 (PB14)  │
│  Pin 23 (SCLK)  │───────────────│  Pin 30 (PB13)  │
│  Pin 24 (CE0)   │───────────────│  Pin 16 (PB12)  │
│  Pin 11 (GPIO17)│───────────────│  Pin 19 (PC7)   │
│  Pin 6 (GND)    │───────────────│  Pin 20 (GND)   │
└─────────────────┘               └─────────────────┘

BMP180 Sensor Module (on Nucleo side)
┌─────────────────┐
│  VCC            │──── 3V3 (Nucleo)
│  GND            │──── GND (Nucleo)
│  SCL            │──── CN10 Pin 3 (PB8)
│  SDA            │──── CN10 Pin 5 (PB9)
└─────────────────┘
```

## Electrical Notes

- **Voltage**: Both boards use 3.3V logic. Do not connect 5V to any Pi GPIO.
- **Ground**: Common ground MUST be connected before any signal lines.
- **SPI Mode**: Mode 0 (CPOL=0, CPHA=0) - verify in firmware and driver.
- **SPI Speed**: Start conservative (1-5 MHz), increase after validation.
- **DATA_READY**: Level-held signal (not pulse). PC7 configured as GPIO output.

## Board Bring-up Checklist

- [ ] Verify MCU marking: STM32F446RET6
- [ ] Record MB1136 PCB revision
- [ ] Photograph board (top/bottom) before changes
- [ ] Confirm ST-LINK VCP works (USART2 on PA2/PA3)
- [ ] Verify SPI2 pins in CubeMX: PB12/PB13/PB14/PB15
- [ ] Confirm PC7 as GPIO output (not SPI2_SCK)
- [ ] Confirm I2C1 on PB8/PB9
- [ ] Check DMA stream mapping for SPI2 in reference manual
- [ ] Verify Nucleo I/O voltage and power jumpers
- [ ] Save final CubeMX `.ioc` file to repository