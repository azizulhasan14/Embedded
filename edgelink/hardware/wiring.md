# Wiring Guide

## Bring-up Order

1. **Power independently first**
   - Power Raspberry Pi via its USB-C supply
   - Power NUCLEO-F446RE via its USB connector (ST-LINK)
   - Verify both boot independently

2. **Connect GND first**
   - Connect Pi Pin 6 (GND) to Nucleo CN10 Pin 20 (GND)
   - Verify continuity with multimeter

3. **Connect SPI signals (boards powered OFF)**
   - Pi Pin 23 (SCLK) → Nucleo CN10 Pin 30 (PB13)
   - Pi Pin 19 (MOSI) → Nucleo CN10 Pin 26 (PB15)
   - Pi Pin 21 (MISO) → Nucleo CN10 Pin 28 (PB14)
   - Pi Pin 24 (CE0) → Nucleo CN10 Pin 16 (PB12)

4. **Connect DATA_READY**
   - Pi Pin 11 (GPIO17) → Nucleo CN10 Pin 19 (PC7)
   - Verify PC7 is configured as GPIO OUTPUT in firmware

5. **Optional: BMP180 I2C sensor**
   - BMP180 module VCC/VIN → Nucleo 3V3 (only if the module supports 3.3V)
   - BMP180 GND → Nucleo GND
   - BMP180 SCL → Nucleo CN10 Pin 3 (PB8 / I2C1_SCL)
   - BMP180 SDA → Nucleo CN10 Pin 5 (PB9 / I2C1_SDA)
   - BMP180 7-bit address is fixed at 0x77
   - Verify the breakout has I2C pull-ups, or add pull-ups to 3.3V

## Verification Steps

### 1. Check Pi SPI Interface
```bash
# Enable SPI in /boot/firmware/config.txt
dtparam=spi=on
dtoverlay=spi0-cs0  # CE0

# Reboot, then check
ls /dev/spidev*
# Should show /dev/spidev0.0
```

### 2. Check Pi GPIO
```bash
# Check GPIO17 is available
ls /sys/class/gpio/  # or use libgpiod
gpioinfo | grep -i gpio17
```

### 3. Test SPI Loopback (Pi only)
```bash
# Connect Pi MOSI (Pin 19) to Pi MISO (Pin 21) temporarily
# Run spidev test
python3 -c "
import spidev
spi = spidev.SpiDev()
spi.open(0, 0)
spi.max_speed_hz = 1000000
resp = spi.xfer2([0xAA, 0x55, 0x0F, 0xF0])
print('Loopback:', [hex(x) for x in resp])
spi.close()
"
# Should print: ['0xaa', '0x55', '0x0f', 0xf0']
```

### 4. Verify Nucleo SPI2 Configuration
In STM32CubeMX:
- SPI2 Mode: **Slave** (Full Duplex)
- NSS: Hardware NSS Input
- Data Size: 8 bits
- CPOL: Low, CPHA: 1st Edge (Mode 0)
- Baud Rate: N/A (slave)
- First Bit: MSB First
- CRC: Disabled (handled in protocol layer)

### 5. Test DATA_READY Signal
```bash
# On Pi, monitor GPIO17
gpiomon --num-events=10 --rising-edge gpiochip0 17
# Should see events when firmware asserts DATA_READY
```

## Common Issues

| Symptom | Likely Cause | Fix |
|---------|--------------|-----|
| No SPI devices on Pi | SPI not enabled | Add `dtparam=spi=on` to config.txt |
| DATA_READY never triggers | PC7 not configured as output | Check CubeMX pin config |
| Garbled SPI data | Wrong SPI mode | Verify CPOL/CPHA on both sides |
| Pi MISO always 0 | Nucleo not driving MISO | Check PB14 alternate function |
| 5V on Pi GPIO | Wrong power connection | Never connect Pi 5V to GPIO |

## Logic Analyzer Probes (Optional)

If available, probe:
- SCLK (Pi Pin 23 / Nucleo Pin 30)
- MOSI (Pi Pin 19 / Nucleo Pin 26)
- MISO (Pi Pin 21 / Nucleo Pin 28)
- CE0 (Pi Pin 24 / Nucleo Pin 16)
- DATA_READY (Pi Pin 11 / Nucleo Pin 19)

Expected: CE0 goes low, SCLK clocks 64 bytes, DATA_READY asserted before transfer.