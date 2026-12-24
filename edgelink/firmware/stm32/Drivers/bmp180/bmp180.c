#include "bmp180.h"

#define BMP180_ADDRESS       0x77U
#define BMP180_REG_ID        0xD0U
#define BMP180_REG_CALIB     0xAAU
#define BMP180_REG_CONTROL   0xF4U
#define BMP180_REG_DATA      0xF6U
#define BMP180_ID            0x55U
#define BMP180_TEMP_COMMAND  0x2EU
#define BMP180_PRESS_COMMAND 0x34U

typedef struct {
    int16_t ac1, ac2, ac3;
    uint16_t ac4, ac5, ac6;
    int16_t b1, b2, mb, mc, md;
} BMP180_Calibration;

static BMP180_Calibration calibration;

static I2C_Status read_word(uint8_t reg, uint16_t *value)
{
    uint8_t msb, lsb;
    I2C_Status status = I2C1_ReadReg(BMP180_ADDRESS, reg, &msb);
    if (status != I2C_OK) return status;
    status = I2C1_ReadReg(BMP180_ADDRESS, (uint8_t)(reg + 1U), &lsb);
    if (status == I2C_OK) *value = ((uint16_t)msb << 8) | lsb;
    return status;
}

static int16_t signed_word(uint16_t value)
{
    return (int16_t)value;
}

BMP180_Status BMP180_Init(void)
{
    uint8_t id;
    if (I2C1_ReadReg(BMP180_ADDRESS, BMP180_REG_ID, &id) != I2C_OK || id != BMP180_ID)
        return BMP180_ERR_NOT_FOUND;

    uint16_t words[11];
    for (uint8_t i = 0; i < 11U; ++i) {
        if (read_word((uint8_t)(BMP180_REG_CALIB + 2U * i), &words[i]) != I2C_OK)
            return BMP180_ERR_I2C;
    }
    calibration.ac1 = signed_word(words[0]);
    calibration.ac2 = signed_word(words[1]);
    calibration.ac3 = signed_word(words[2]);
    calibration.ac4 = words[3];
    calibration.ac5 = words[4];
    calibration.ac6 = words[5];
    calibration.b1 = signed_word(words[6]);
    calibration.b2 = signed_word(words[7]);
    calibration.mb = signed_word(words[8]);
    calibration.mc = signed_word(words[9]);
    calibration.md = signed_word(words[10]);
    if (calibration.ac4 == 0U || calibration.ac5 == 0U || calibration.md == 0)
        return BMP180_ERR_CALIBRATION;
    return BMP180_OK;
}

BMP180_Status BMP180_ReadSample(BMP180_Sample *sample, BMP180_DelayMs delay_ms)
{
    if (sample == 0 || delay_ms == 0) return BMP180_ERR_I2C;

    uint16_t raw_temperature, raw_pressure;
    if (I2C1_WriteReg(BMP180_ADDRESS, BMP180_REG_CONTROL, BMP180_TEMP_COMMAND) != I2C_OK)
        return BMP180_ERR_I2C;
    delay_ms(5U);
    if (read_word(BMP180_REG_DATA, &raw_temperature) != I2C_OK)
        return BMP180_ERR_I2C;

    if (I2C1_WriteReg(BMP180_ADDRESS, BMP180_REG_CONTROL, BMP180_PRESS_COMMAND) != I2C_OK)
        return BMP180_ERR_I2C;
    delay_ms(5U); /* OSS=0 pressure conversion time */
    if (read_word(BMP180_REG_DATA, &raw_pressure) != I2C_OK)
        return BMP180_ERR_I2C;

    int32_t x1 = (((int32_t)raw_temperature - calibration.ac6) * calibration.ac5) >> 15;
    int32_t denominator = x1 + calibration.md;
    if (denominator == 0) return BMP180_ERR_CALIBRATION;
    int32_t x2 = ((int32_t)calibration.mc * 2048) / denominator;
    int32_t b5 = x1 + x2;
    sample->temperature_tenths_c = (b5 + 8) >> 4;

    int32_t b6 = b5 - 4000;
    x1 = ((int32_t)calibration.b2 * ((b6 * b6) >> 12)) >> 11;
    x2 = ((int32_t)calibration.ac2 * b6) >> 11;
    int32_t x3 = x1 + x2;
    int32_t b3 = ((((int32_t)calibration.ac1 * 4 + x3) + 2) >> 2);
    x1 = ((int32_t)calibration.ac3 * b6) >> 13;
    x2 = ((int32_t)calibration.b1 * ((b6 * b6) >> 12)) >> 16;
    x3 = (x1 + x2 + 2) >> 2;
    uint32_t b4 = ((uint32_t)calibration.ac4 * (uint32_t)(x3 + 32768)) >> 15;
    if (raw_pressure < (uint32_t)b3 || b4 == 0U) return BMP180_ERR_CALIBRATION;
    uint32_t b7 = (raw_pressure - (uint32_t)b3) * 50000U;
    int32_t pressure = b7 < 0x80000000U ? (int32_t)((b7 * 2U) / b4)
                                             : (int32_t)((b7 / b4) * 2U);
    x1 = (int32_t)(((uint32_t)pressure >> 8) * ((uint32_t)pressure >> 8));
    x1 = (x1 * 3038) >> 16;
    x2 = (-7357 * pressure) >> 16;
    pressure += (x1 + x2 + 3791) >> 4;
    if (pressure <= 0) return BMP180_ERR_CALIBRATION;
    sample->pressure_pa = (uint32_t)pressure;
    return BMP180_OK;
}
