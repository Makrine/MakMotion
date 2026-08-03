#ifndef BME280_WRAPPER_H_
#define BME280_WRAPPER_H_

#include <stdint.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor_data_types.h>
#include <zephyr/rtio/rtio.h>

typedef struct {
	int32_t temperature;
    int32_t pressure;
    int32_t humidity;

    uint8_t temp_shift;
    uint8_t pressure_shift;
    uint8_t humidity_shift;
} bme280_data;


const struct device * init_bme280();
bme280_data read_bme280();

#endif