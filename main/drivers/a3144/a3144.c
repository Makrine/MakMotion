#include "a3144.h" 


void a3144_pulse_detected(a3144_t *sensor)
{
    int64_t now = sensor->get_time_us();

    sensor->previous_pulse_time = sensor->last_pulse_time;
    sensor->last_pulse_time = now;

}

float get_speed(a3144_t *sensor, int64_t now) {
    int64_t delta = sensor->last_pulse_time - sensor->previous_pulse_time;
    if (now - sensor->last_pulse_time > 2000000) { // if more than 2 seconds have passed since the last pulse, reset previous state
        return 0;
    }
    if (delta <= 0) { // if delta is invalid (negative or too large), return 0 speed
        return 0; // return 0 speed if delta is invalid
    }

    if (sensor->wheel_circumference_m <= 0) { // if not set, calculate wheel circumference
        sensor->wheel_circumference_m = sensor->wheel_size_mm / 1000.0f;
    }

    float revolutions_per_second = 1.0f / (delta / 1000000.0f);
    float rpm = revolutions_per_second * 60.0f; // convert to RPM

    return (rpm * sensor->wheel_circumference_m * 60.0f / 1000.0f) ; // convert to km/h

}