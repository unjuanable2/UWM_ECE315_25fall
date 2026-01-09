/**
 * @file ece315_leds.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#ifndef ECE315_LEDS_H
#define ECE315_LEDS_H

#include <stdint.h>
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

// macros for the spi interface
#define SPI_PORT spi0
#define SPI_SCK_PIN 2 
#define SPI_MOSI_PIN 3 
#define SPI_MISO_PIN 4 
#define SPI_CS_PIN 5

typedef struct led_packet
{
    uint8_t command;
    uint8_t blue;
    uint8_t green;
    uint8_t red;
} led_packet_t;

extern led_packet_t LEDs[];
void ece315_spi_init(void);
void ece315_leds_rotate(void);

#endif