/**
 * @file ece315_buzzer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#ifndef ECE315_BUZZER_H
#define ECE315_BUZZER_H

#include <stdint.h>
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

// Macro for Buzzer
#define BUZZER_PIN 7

void ece315_buzzer_init(uint8_t pwm_pin, uint8_t freq, uint8_t duty_cycle);
void ece315_buzzer_on(void);
void ece315_buzzer_off(void);

#endif