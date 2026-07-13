#ifndef ACCEL_GYRO_H
#define ACCEL_GYRO_H

#include "i2c.h"
#include "draw.h"

typedef struct {
    short x, y, z; // expressed in mg
} axes_t;

enum gy521_register {
    GY_WHO_AM_I     = 0x75,
    CONFIG_ACCEL    = 0x1C,
    READINGS_ACCEL  = 0x3B,
    PWR_MGMT_1      = 0x6B,
};

//note from derek: took out static so it's accessible across files
i2c_device_t *gy521_init(void);

short extract_reading(uint8_t *bytes);

void gy521_read(i2c_device_t *dev, axes_t *p);

void test_accel_gyro(void);

direction_type_t give_direction(i2c_device_t *gy, axes_t a);


#endif
