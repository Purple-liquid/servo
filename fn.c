#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "fn.h"

void set_servo(int pin, float degree) {
    if(degree < 0.0f) degree = 0.0f;
    if(degree > 180.0f) degree = 180.0f;

    uint32_t duty_us = 500 + (uint32_t)((degree / 180.0f) * 2000.0f);

    pwm_set_gpio_level(pin, duty_us);
}