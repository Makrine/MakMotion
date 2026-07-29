// I used the official ESP-IDF example for i2c as a template
#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/i2c_master.h"

static const char *TAG = "example";

#define I2C_MASTER_SCL_IO           CONFIG_I2C_MASTER_SCL       /*!< GPIO number used for I2C master clock */
#define I2C_MASTER_SDA_IO           CONFIG_I2C_MASTER_SDA       /*!< GPIO number used for I2C master data  */
#define I2C_MASTER_NUM              I2C_NUM_0                   /*!< I2C port number for master dev */
#define I2C_MASTER_FREQ_HZ          CONFIG_I2C_MASTER_FREQUENCY /*!< I2C master clock frequency */
#define I2C_MASTER_TX_BUF_DISABLE   0                           /*!< I2C master doesn't need buffer */
#define I2C_MASTER_RX_BUF_DISABLE   0                           /*!< I2C master doesn't need buffer */
#define I2C_MASTER_TIMEOUT_MS       1000

#define BME280_SENSOR_ADDR         0x76        /*!< Address of the BME280 sensor */
#define BME280_RESET_REG_ADDR      0xE0        /*!< Register addresses of the reset register */
#define BME280_WHO_AM_I_REG_ADDR   0xD0        /*!< Register addresses of the "who am I" register */
#define BME280_CTRL_REG1_ADDR      0xF4        /*!< Register addresses of the control register 1 */
#define BME280_RESET_BIT           0xB6

/**
 * @brief Read a sequence of bytes from a BME280 sensor registers
 */
static esp_err_t bme280_register_read(i2c_master_dev_handle_t dev_handle, uint8_t reg_addr, uint8_t *data, size_t len)
{
    return i2c_master_transmit_receive(dev_handle, &reg_addr, 1, data, len, I2C_MASTER_TIMEOUT_MS);
}

/**
 * @brief Write a byte to a BME280 sensor register
 */
static esp_err_t bme280_register_write_byte(i2c_master_dev_handle_t dev_handle, uint8_t reg_addr, uint8_t data)
{
    uint8_t write_buf[2] = {reg_addr, data};
    return i2c_master_transmit(dev_handle, write_buf, sizeof(write_buf), I2C_MASTER_TIMEOUT_MS);
}

/**
 * @brief Reset the BME280 sensor
 */
static esp_err_t bme280_reset(i2c_master_dev_handle_t dev_handle)
{
    return bme280_register_write_byte(dev_handle, BME280_RESET_REG_ADDR, BME280_RESET_BIT);
}

/**
 * @brief i2c master initialization
 */
static void i2c_master_init(i2c_master_bus_handle_t *bus_handle, i2c_master_dev_handle_t *dev_handle)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, bus_handle));

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = BME280_SENSOR_ADDR,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(*bus_handle, &dev_config, dev_handle));
}

void app_main(void)
{
    uint8_t data[2];
    i2c_master_bus_handle_t bus_handle;
    i2c_master_dev_handle_t dev_handle;
    
    i2c_master_init(&bus_handle, &dev_handle);
    ESP_LOGI(TAG, "I2C initialized successfully");

    // Scan for devices on the I2C bus
    // ESP_LOGI(TAG, "Scanning for I2C devices...");
    // for (uint8_t addr = 1; addr < 127; addr++) {
    //     // i2c_master_probe physically checks the bus for an ACK at the given address
    //     esp_err_t err = i2c_master_probe(bus_handle, addr, I2C_MASTER_TIMEOUT_MS);
        
    //     if (err == ESP_OK) {
    //         ESP_LOGI(TAG, "Found device at address 0x%02X", addr);
    //     }
    // }

    ESP_ERROR_CHECK(bme280_reset(dev_handle));

    ESP_ERROR_CHECK(bme280_register_read(dev_handle, BME280_WHO_AM_I_REG_ADDR, data, 1));
    ESP_LOGI(TAG, "WHO_AM_I = %X", data[0]);

    /* Demonstrate writing by resetting the BME280 */
    //ESP_ERROR_CHECK(bme280_register_write_byte(dev_handle, BME280_CTRL_REG1_ADDR, 1 << BME280_RESET_BIT));

    // ESP_ERROR_CHECK(i2c_master_bus_rm_device(dev_handle));
    // ESP_ERROR_CHECK(i2c_del_master_bus(bus_handle));
    // ESP_LOGI(TAG, "I2C de-initialized successfully");
}