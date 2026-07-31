#include "../../hal/i2c/i2c.h"
#include "esp32_i2c.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "sdkconfig.h"


#define I2C_MASTER_SCL_IO           CONFIG_I2C_MASTER_SCL       /*!< GPIO number used for I2C master clock */
#define I2C_MASTER_SDA_IO           CONFIG_I2C_MASTER_SDA       /*!< GPIO number used for I2C master data  */
#define I2C_MASTER_NUM              I2C_NUM_0                   /*!< I2C port number for master dev */
#define I2C_MASTER_FREQ_HZ          CONFIG_I2C_MASTER_FREQUENCY /*!< I2C master clock frequency */
#define I2C_MASTER_TX_BUF_DISABLE   0                           /*!< I2C master doesn't need buffer */
#define I2C_MASTER_RX_BUF_DISABLE   0                           /*!< I2C master doesn't need buffer */
#define I2C_MASTER_TIMEOUT_MS       1000


esp_err_t bme280_register_read(i2c_master_dev_handle_t dev_handle, uint8_t reg_addr, uint8_t *data, size_t len)
{
    return i2c_master_transmit_receive(dev_handle, &reg_addr, 1, data, len, I2C_MASTER_TIMEOUT_MS);
}

int esp32_i2c_read(void *handle,
                    uint8_t reg,
                    uint8_t *data,
                    uint16_t len)
{
    i2c_master_dev_handle_t dev = handle;

    return bme280_register_read(dev, reg, data, len);
}

int esp32_i2c_write(void *handle,
                    uint8_t reg,
                    const uint8_t *data,
                    uint16_t len)
{
    i2c_master_dev_handle_t dev = handle;

    uint8_t buffer[len + 1];

    buffer[0] = reg;
    memcpy(&buffer[1], data, len);

    esp_err_t ret = i2c_master_transmit(
        dev,
        buffer,
        len + 1,
        -1
    );

    return (ret == ESP_OK) ? 0 : -1;
}


int esp32_i2c_add_device(
        void *bus_handle,
        uint8_t address,
        i2c_device_t *device)
{
    i2c_master_dev_handle_t dev;


    i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = address,
        .scl_speed_hz = 400000,
    };


    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(
            bus_handle,
            &config,
            &dev
        )
    );


    device->handle = dev;
    device->read = esp32_i2c_read;
    device->write = esp32_i2c_write;

    return 0;
}


void esp32_i2c_init(i2c_bus_t *bus)
{
    i2c_master_bus_handle_t handle;

    i2c_master_bus_config_t config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };


    ESP_ERROR_CHECK(
        i2c_new_master_bus(&config, &handle)
    );


    bus->handle = handle;
    bus->add_device = esp32_i2c_add_device;
}

