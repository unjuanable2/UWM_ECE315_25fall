/**
 * @file ece315_leds.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "ece315_leds.h"

led_packet_t LEDs[14] =
    {
        {.command = 0x00, .blue = 0x00, .green = 0x00, .red = 0x00}, // LEDs[0]  -- Start of Frame
        {.command = 0x9f, .blue = 0x00, .green = 0x00, .red = 0x3f}, // LEDs[1]
        {.command = 0x9f, .blue = 0x00, .green = 0x00, .red = 0x3f}, // LEDs[2]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[3]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[4]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[5]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x00}, // LEDs[6]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x00}, // LEDs[7]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x00}, // LEDs[8]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[9]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[10]
        {.command = 0x9f, .blue = 0x00, .green = 0x3f, .red = 0x3f}, // LEDs[11]
        {.command = 0x9f, .blue = 0x00, .green = 0x00, .red = 0x3f}, // LEDs[12]
        {.command = 0xff, .blue = 0xff, .green = 0xff, .red = 0xff}  // LEDs[13] -- End of Frame
};


void ece315_spi_init(void)
{  
  spi_init(SPI_PORT, 1000000); // 1 MHz
  gpio_set_function(SPI_SCK_PIN, GPIO_FUNC_SPI);
  gpio_set_function(SPI_MOSI_PIN, GPIO_FUNC_SPI);
  gpio_set_function(SPI_MISO_PIN, GPIO_FUNC_SPI);
  gpio_init(SPI_CS_PIN);
  gpio_set_dir(SPI_CS_PIN, GPIO_OUT);
  gpio_put(SPI_CS_PIN, 1); // Set CS high (inactive)
}

void ece315_leds_rotate(void)
{
    led_packet_t temp;

    temp = LEDs[1];

    for (int i = 2; i < 13; i++)
    {
        LEDs[i - 1] = LEDs[i];
    }

    LEDs[12] = temp;
}