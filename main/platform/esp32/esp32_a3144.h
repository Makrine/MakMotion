#ifndef ESP_A3144__H
#define ESP_A3144__H
#include "../../drivers/a3144/a3144.h"
#include <stdint.h>
#include "freertos/FreeRTOS.h"

#define HALL_PIN 18

void esp32_hall_isr_handler(void *arg);

#endif // ESP_A3144__H