#include "esp32_a3144.h"
#include "driver/gpio.h"
#include "esp_timer.h"

void IRAM_ATTR esp32_hall_isr_handler(void *arg)
{
    a3144_pulse_detected((a3144_t *)arg);
}
