#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "fn.h"

#define SERVO_PIN 0
#define BTN_PIN 1

int main() {
    stdio_init_all();

    // Инициализация кнопки
    gpio_init(BTN_PIN);
    gpio_set_dir(BTN_PIN, GPIO_IN);
    gpio_pull_up(BTN_PIN);

    // Настройка ШИМ (PWM)
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(SERVO_PIN);
    pwm_set_wrap(slice, 20000);
    pwm_set_clkdiv(slice, 150.0f); 
    pwm_set_enabled(slice, true);

    bool examination = true;
    int position = 0;

    while(1) {
        if(gpio_get(BTN_PIN) == 0 && examination == true) {
            if (position == 0) position = 1;
            else if (position == 1) position = 2;
            else position = 0;

            examination = false; 
        } else if (gpio_get(BTN_PIN) != 0) {
            examination = true;
        }

        switch(position) {
            case 0:
                set_servo(SERVO_PIN, 0);
                break;
            case 1:
                set_servo(SERVO_PIN, 90);
                break;
            case 2:
                set_servo(SERVO_PIN, 180);
                break;
        }

        sleep_ms(10);
    }
}
