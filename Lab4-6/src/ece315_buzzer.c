/**
 * @file ece315_buzzer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "ece315_buzzer.h"

/* Returns the slice number for the specified PWM pin */
void ece315_buzzer_init(uint8_t pwm_pin, uint8_t freq, uint8_t duty_cycle)
{
    // Initialize the GPIO pin for the buzzer
    gpio_set_function(pwm_pin, GPIO_FUNC_PWM);

    uint slice_num = pwm_gpio_to_slice_num(pwm_pin);

    pwm_set_clkdiv(slice_num, 125.0f); // Set clock divider to 125 for 1 MHz clock

    uint32_t wrap = (1000000 / freq) - 1; // Calculate the wrap value for the desired frequency

    pwm_set_wrap(slice_num, wrap); // Set the wrap value for the desired frequency

    // set the duty cycle
    pwm_set_chan_level(slice_num, pwm_gpio_to_channel(pwm_pin), wrap/2);
}

void ece315_buzzer_on(void)
{
    pwm_set_enabled(pwm_gpio_to_slice_num(BUZZER_PIN), true);
}

void ece315_buzzer_off(void)
{
    pwm_set_enabled(pwm_gpio_to_slice_num(BUZZER_PIN), false);
}

