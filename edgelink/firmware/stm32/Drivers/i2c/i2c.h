#ifndef EDGELINK_I2C_H
#define EDGELINK_I2C_H

#include <stdint.h>

typedef enum {
    I2C_OK = 0,
    I2C_ERR_NACK,
    I2C_ERR_BUS,
    I2C_ERR_TIMEOUT
} I2C_Status;

void I2C1_Init(void);
I2C_Status I2C1_ReadReg(uint8_t address, uint8_t reg, uint8_t *value);
I2C_Status I2C1_WriteReg(uint8_t address, uint8_t reg, uint8_t value);

#endif
