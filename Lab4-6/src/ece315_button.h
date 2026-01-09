/**
 * @file ece315_button.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#ifndef ECE315_BUTTON_H
#define ECE315_BUTTON_H

#include <stdbool.h>
#include "hardware/gpio.h"
#include "pico/stdlib.h"

// Macros for Button
#define BUTTON_PIN 0

void ece315_button_init(void);
bool ece315_button_pressed(void);

#endif