#ifndef I2C_H
#define I2C_H

#include <stdint.h>


typedef struct {

    void *handle;

    int (*read)(void *handle,
                uint8_t reg,
                uint8_t *data,
                uint16_t len);

    int (*write)(void *handle,
                 uint8_t reg,
                 const uint8_t *data,
                 uint16_t len);

} i2c_device_t;



typedef struct {

    void *handle;

    int (*add_device)(void *bus_handle,
                      uint8_t address,
                      i2c_device_t *device);

} i2c_bus_t;


#endif