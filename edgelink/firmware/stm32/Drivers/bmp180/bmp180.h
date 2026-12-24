#ifndef EDGELINK_BMP180_H
#define EDGELINK_BMP180_H

#include <stdint.h>
#include "i2c.h"

typedef struct {
    int32_t temperature_tenths_c;
    uint32_t pressure_pa;
} BMP180_Sample;

typedef enum {
    BMP180_OK = 0,
    BMP180_ERR_NOT_FOUND,
    BMP180_ERR_I2C,
    BMP180_ERR_CALIBRATION
} BMP180_Status;

typedef void (*BMP180_DelayMs)(uint32_t ms);

BMP180_Status BMP180_Init(void);
BMP180_Status BMP180_ReadSample(BMP180_Sample *sample, BMP180_DelayMs delay_ms);

#endif
