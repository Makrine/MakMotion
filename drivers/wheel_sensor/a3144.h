#ifndef A3144_H_
#define A3144_H_

#include <stdint.h>
#include <zephyr/drivers/gpio.h>


typedef struct {
    uint16_t wheel_size_mm;

    volatile int64_t last_pulse_time;
    volatile int64_t previous_pulse_time;

    int8_t previous_state;
    int8_t current_state;
} a3144_t;

static const struct gpio_dt_spec hall_a3144 = GPIO_DT_SPEC_GET(DT_ALIAS(my_hall_sensor), gpios);

a3144_t init_hall_sensor(uint16_t wheel_size_mm);
int8_t read_hall_sensor();

void a3144_pulse_detected(a3144_t *sensor);
uint32_t get_speed(a3144_t *sensor);

#endif