#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/dsp/print_format.h>
#if CONFIG_WHEEL_SENSOR
#include "a3144.h"
#endif
#if CONFIG_BME280_WRAPPER
#include "bme280_wrapper.h"
#endif
#include <zephyr/logging/log.h>

// settings
static const int32_t sleep_time_ms = 10;
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

uint16_t wheel_size = 2100;

int main(void) {
#if CONFIG_BME280_WRAPPER
	bme280_data sensor_data;
	const struct device *dev = init_bme280();
	if(dev == NULL)
		return 0;
#endif

#if CONFIG_WHEEL_SENSOR
	uint32_t speed = 0;
	a3144_t hall_sensor = init_hall_sensor(wheel_size);
#endif


    while (1) {
#if CONFIG_WHEEL_SENSOR
		speed = get_speed(&hall_sensor);
#endif
#if CONFIG_BME280_WRAPPER
		sensor_data = read_bme280(dev);
#endif

#if CONFIG_WHEEL_SENSOR && CONFIG_BME280_WRAPPER
		LOG_INF("Temp: %s%d.%d C, Pressure: %s%d.%d Pa, Humidity: %s%d.%d %% Speed: %d.%02d km/h\n",
			PRIq_arg(sensor_data.temperature, 6, sensor_data.temp_shift),
			PRIq_arg(sensor_data.pressure, 6, sensor_data.pressure_shift),
			PRIq_arg(sensor_data.humidity, 6, sensor_data.humidity_shift),
			speed/100, speed%100);
#endif
		k_msleep(sleep_time_ms);
	}

    

    return 0;
}