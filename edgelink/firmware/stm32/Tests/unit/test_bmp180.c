#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "bmp180.h"

static uint8_t registers[256];
static int fail_reads;
static uint32_t delay_total;

I2C_Status I2C1_ReadReg(uint8_t address, uint8_t reg, uint8_t *value)
{
    assert(address == 0x77U);
    if (fail_reads) return I2C_ERR_NACK;
    *value = registers[reg];
    return I2C_OK;
}

I2C_Status I2C1_WriteReg(uint8_t address, uint8_t reg, uint8_t value)
{
    assert(address == 0x77U);
    assert(reg == 0xF4U);
    registers[reg] = value;
    if (value == 0x2EU) {
        registers[0xF6] = 0x6CU; registers[0xF7] = 0xFA; /* UT=27898 */
    } else {
        registers[0xF6] = 0x5DU; registers[0xF7] = 0x23; registers[0xF8] = 0x00;
    }
    return I2C_OK;
}

void I2C1_Init(void) { }
static void delay_ms(uint32_t ms) { delay_total += ms; }

static void put_word(uint8_t reg, uint16_t value)
{
    registers[reg] = (uint8_t)(value >> 8);
    registers[reg + 1U] = (uint8_t)value;
}

int main(void)
{
    memset(registers, 0, sizeof(registers));
    registers[0xD0] = 0x55;
    put_word(0xAA, 408); put_word(0xAC, (uint16_t)-72); put_word(0xAE, (uint16_t)-14383);
    put_word(0xB0, 32741); put_word(0xB2, 32757); put_word(0xB4, 23153);
    put_word(0xB6, 6190); put_word(0xB8, 4); put_word(0xBA, (uint16_t)-32768);
    put_word(0xBC, (uint16_t)-8711); put_word(0xBE, 2868);
    assert(BMP180_Init() == BMP180_OK);

    BMP180_Sample sample;
    assert(BMP180_ReadSample(&sample, delay_ms) == BMP180_OK);
    assert(sample.temperature_tenths_c == 150);
    assert(sample.pressure_pa == 69964U);
    assert(delay_total == 10U);

    registers[0xD0] = 0x60;
    assert(BMP180_Init() == BMP180_ERR_NOT_FOUND);
    registers[0xD0] = 0x55;
    fail_reads = 1;
    assert(BMP180_Init() == BMP180_ERR_NOT_FOUND);
    assert(BMP180_ReadSample(&sample, delay_ms) == BMP180_ERR_I2C);
    assert(BMP180_ReadSample(&sample, 0) == BMP180_ERR_I2C);
    return 0;
}
