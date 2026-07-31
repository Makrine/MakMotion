#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "drivers/bme280/bme280.h"
#include "hal/i2c/i2c.h"
#include "platform/esp32/esp32_i2c.h"
#include "drivers/a3144/a3144.h"
#include "platform/esp32/esp32_a3144.h"
#include "esp_timer.h"

static const char *TAG = "MakMotion";


esp_err_t esp32_gpio_init(a3144_t *hall_sensor) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << HALL_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE, // Trigger on falling edge (active low)
    };
    gpio_config(&io_conf);

    gpio_install_isr_service(0);

    gpio_isr_handler_add(
        HALL_PIN,
        esp32_hall_isr_handler,
        hall_sensor
    );

    return ESP_OK;
}


void app_main(void)
{
    a3144_t hall_sensor = {
        .get_time_us = esp_timer_get_time,
        .wheel_size_mm = 2100,
    };
    i2c_bus_t bus;
 
    esp32_gpio_init(&hall_sensor);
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
        int64_t now = esp_timer_get_time();


        float speed = get_speed(&hall_sensor, now);
        ESP_LOGI(TAG,
            "Speed: %.2f km/h",
            speed);
        bme280_data_t sensor_data = bme280_readVal(&sensor);
        ESP_LOGI(TAG, "Temperature: %.2f °C, Humidity: %.2f %%, Pressure: %.2f hPa", sensor_data.temp, sensor_data.humidity, sensor_data.pressure);
        vTaskDelay(pdMS_TO_TICKS(100));
    }

}