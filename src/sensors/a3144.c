#include "a3144.h"
#include <zephyr/kernel.h>

uint64_t get_now() {
    return k_ticks_to_us_floor64(k_uptime_ticks());
}

a3144_t init_hall_sensor(uint16_t wheel_size_mm) {

    a3144_t sensor = {
        .wheel_size_mm = wheel_size_mm,
        .last_pulse_time = 0,
        .previous_pulse_time = 0,
        .current_state = 0,
        .previous_state = 0
    };

    int ret;

    if(!gpio_is_ready_dt(&hall_a3144)) {
        printk("ERROR: hall sensor not ready\n");
        return sensor;
    }

	// set the btn as input
    ret = gpio_pin_configure_dt(&hall_a3144, GPIO_INPUT);
    if(ret < 0) {
        return sensor;
    }

    return sensor;
}

int8_t read_hall_sensor() {
    int state = gpio_pin_get_dt(&hall_a3144);

    if(state < 0) {
        printk("Error %d: failed to read hall effect pin\n", state);
    } 

    return state;
}

void a3144_pulse_detected(a3144_t *sensor)
{
    int8_t current_state = read_hall_sensor();

    sensor->previous_state = sensor->current_state;
    sensor->current_state = current_state;

    // detect positive edge
    if(sensor->previous_state == 0 && sensor->current_state == 1) {
        printk("Positive edge\n");
        int64_t now = get_now();

        sensor->previous_pulse_time = sensor->last_pulse_time;
        sensor->last_pulse_time = now;
    }

}



uint32_t get_speed(a3144_t *sensor) {
    a3144_pulse_detected(sensor);

    int64_t delta = sensor->last_pulse_time - sensor->previous_pulse_time;
    if (get_now() - sensor->last_pulse_time > 2000000) { // if more than 2 seconds have passed since the last pulse, reset previous state
        return 0;
    }
    if (delta <= 0) { // if delta is invalid (negative or too large), return 0 speed
        return 0; // return 0 speed if delta is invalid
    }
    printk("prev: %lld, last: %lld",sensor->previous_pulse_time, sensor->last_pulse_time);

    return (sensor->wheel_size_mm * 360000ULL) / delta;
    // float revolutions_per_second = 1.0f / (delta / 1000000.0f);
    // float rpm = revolutions_per_second * 60.0f; // convert to RPM

    // return (rpm * sensor->wheel_circumference_m_x1000 * 60.0f / 1000.0f) ; // convert to km/h

}

