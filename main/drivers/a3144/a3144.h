#ifndef A3144_H
#define A3144_H

#include <stdint.h>

typedef struct {
    uint16_t wheel_size_mm;
    float wheel_circumference_m;

    volatile int64_t last_pulse_time;
    volatile int64_t previous_pulse_time;

    int64_t (*get_time_us)(void);
} a3144_t;

void a3144_pulse_detected(a3144_t *sensor);
float get_speed(a3144_t *sensor, int64_t now);

#endif // A3144_H