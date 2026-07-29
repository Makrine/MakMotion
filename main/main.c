#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "drivers/bme280/bme280.h"
#include "hal/i2c/i2c.h"
#include "platform/esp32/esp32_i2c.h"

static const char *TAG = "MakMotion";



void app_main(void)
{

    i2c_bus_t bus;

    esp32_i2c_init(&bus);


    i2c_device_t bme280_i2c;

    bus.add_device(
        bus.handle,
        BME280_SLAVE_ADDRESS,
        &bme280_i2c
    );

    bme280_t sensor = {
        .handle = bme280_i2c.handle,
        .read = bme280_i2c.read,
        .write = bme280_i2c.write
    };

    uint8_t data[2];

    ESP_ERROR_CHECK(bme280_get_id(&sensor, data));
    ESP_LOGI(TAG, "ID = %X", data[0]);

    bme280_init(&sensor);
    while (1) {
        bme280_data_t sensor_data = bme280_readVal(&sensor);
        ESP_LOGI(TAG, "Temperature: %.2f °C, Humidity: %.2f %%, Pressure: %.2f hPa", sensor_data.temp, sensor_data.humidity, sensor_data.pressure);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

}