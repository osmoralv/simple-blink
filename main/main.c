/*
 * Simple LED Blink Example for Seeedstudio XIAO ESP32C6
 *
 * This code blinks an LED connected to a specific GPIO pin.
 * It's a basic "Hello, World!" for hardware to ensure the
 * toolchain and board are working correctly.
 */

#include <stdio.h>
// Include FreeRTOS headers for task management and delays
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
// Include GPIO driver header for controlling hardware pins
#include "driver/gpio.h"

// --- Configuration ---

// Define the GPIO pin number the LED is connected to.
// For the Seeedstudio XIAO ESP32C6, the user LED is on GPIO 15.
static const gpio_num_t led_pin = GPIO_NUM_15;

// Define the blink period (time for one full cycle: on + off).
// We'll toggle the LED every 500ms, so the full period is 1000ms (1 second).
static const uint32_t sleep_time_ms = 500;

// --- Main Application Entry Point ---

void app_main(void)
{
    // Variable to hold the current state of the LED (0 = OFF, 1 = ON)
    uint8_t led_state = 0;

    // --- GPIO Initialization ---

    // Reset the pin to its default state (clears any previous configuration)
    gpio_reset_pin(led_pin);
    
    // Set the GPIO direction to OUTPUT
    gpio_set_direction(led_pin, GPIO_MODE_OUTPUT);

    // --- Main Loop ---
    while (1)
    {
        // Toggle the LED state
        // If led_state is 0, it becomes 1 (true)
        // If led_state is 1, it becomes 0 (false)
        led_state = !led_state;
        
        // Set the physical GPIO pin to the new state
        gpio_set_level(led_pin, led_state);

        // Delay the task for the specified amount of time.
        // vTaskDelay uses "ticks" as its unit, so we convert
        // our milliseconds value to ticks using the portTICK_PERIOD_MS macro.
        vTaskDelay(sleep_time_ms / portTICK_PERIOD_MS);
    }
}