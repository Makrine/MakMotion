#include "bme280_wrapper.h"

const struct device *const dev = DEVICE_DT_GET_ANY(bosch_bme280); 

SENSOR_DT_READ_IODEV(iodev, DT_COMPAT_GET_ANY_STATUS_OKAY(bosch_bme280),
		{SENSOR_CHAN_AMBIENT_TEMP, 0},
		{SENSOR_CHAN_HUMIDITY, 0},
		{SENSOR_CHAN_PRESS, 0});

RTIO_DEFINE(ctx, 1, 1);

static const struct device *check_bme280_device(void)
{
	if (dev == NULL) {
		/* No such node, or the node does not have status "okay". */
		printk("\nError: no device found.\n");
		return NULL;
	}

	if (!device_is_ready(dev)) {
		printk("\nError: Device \"%s\" is not ready; "
		       "check the driver initialization logs for errors.\n",
		       dev->name);
		return NULL;
	}

	printk("Found device \"%s\", getting sensor data\n", dev->name);
	return dev;
}


const struct device * init_bme280() {
	const struct device *dev0 = check_bme280_device();

	return dev0;
}

bme280_data read_bme280(struct device * dev0) {

	bme280_data sensor_data = {0, 0, 0};

	uint8_t buf[128];

	int rc = sensor_read(&iodev, &ctx, buf, 128);

	if (rc != 0) {
		printk("%s: sensor_read() failed: %d\n", dev0->name, rc);
		return sensor_data;
	}

	const struct sensor_decoder_api *decoder;

	rc = sensor_get_decoder(dev0, &decoder);

	if (rc != 0) {
		printk("%s: sensor_get_decode() failed: %d\n", dev0->name, rc);
		return sensor_data;
	}

	uint32_t temp_fit = 0;
	struct sensor_q31_data temp_data = {0};

	decoder->decode(buf,
		(struct sensor_chan_spec) {SENSOR_CHAN_AMBIENT_TEMP, 0},
		&temp_fit, 1, &temp_data);

	uint32_t press_fit = 0;
	struct sensor_q31_data press_data = {0};

	decoder->decode(buf,
			(struct sensor_chan_spec) {SENSOR_CHAN_PRESS, 0},
			&press_fit, 1, &press_data);

	uint32_t hum_fit = 0;
	struct sensor_q31_data hum_data = {0};

	decoder->decode(buf,
			(struct sensor_chan_spec) {SENSOR_CHAN_HUMIDITY, 0},
			&hum_fit, 1, &hum_data);

	// printk("temp: %s%d.%d; press: %s%d.%d; humidity: %s%d.%d\n",
	// 	PRIq_arg(temp_data.readings[0].temperature, 6, temp_data.shift),
	// 	PRIq_arg(press_data.readings[0].pressure, 6, press_data.shift),
	// 	PRIq_arg(hum_data.readings[0].humidity, 6, hum_data.shift));

	sensor_data.temperature = temp_data.readings[0].temperature;
	sensor_data.temp_shift = temp_data.shift;

	sensor_data.humidity = hum_data.readings[0].temperature;
	sensor_data.humidity_shift = hum_data.shift;

	sensor_data.pressure = press_data.readings[0].temperature;
	sensor_data.pressure_shift = press_data.shift;

	return sensor_data;

}
