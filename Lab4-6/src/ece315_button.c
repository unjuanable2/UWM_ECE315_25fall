/**
 * @file ece315_button.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-07-09
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include "ece315_button.h"

void ece315_button_init(void)
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
}

bool ece315_button_pressed(void)
{
    static bool last_button_state = false;
    bool current_button_state = gpio_get(BUTTON_PIN);
    bool return_value = false;

    if( !current_button_state && last_button_state ) {
        // Button was pressed
        return_value = true;
    }     
    
    last_button_state = current_button_state;
    return return_value;
}
