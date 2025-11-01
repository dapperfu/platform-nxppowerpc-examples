/*
 * Arduino Blink Example for DEVKIT-MPC5744P
 * 
 * This example demonstrates basic Arduino-style programming:
 * - Simple LED blink using digitalWrite() and delay()
 * - Arduino setup() and loop() functions
 * - Running on top of FreeRTOS
 * 
 * Hardware: DEVKIT-MPC5744P with RGB LED or any GPIO pin
 * 
 * Note: Adjust LED_BUILTIN pin number based on your board configuration
 * For DEVKIT-MPC5744P, you may need to configure an LED pin manually
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>

void setup(void)
{
    // Initialize LED pin as output
    // Note: LED_BUILTIN is defined in Arduino.h (default 13)
    // For DEVKIT-MPC5744P, you may need to use a specific GPIO pin
    // Example: pinMode(PC11, OUTPUT); for a specific pin
    pinMode(LED_BUILTIN, OUTPUT);
    
    // Optionally configure additional pins
    // pinMode(PC11, OUTPUT);  // Example: Red LED on PC11
}

void loop(void)
{
    // Turn LED on
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);  // Wait 500ms (uses FreeRTOS vTaskDelay internally)
    
    // Turn LED off
    digitalWrite(LED_BUILTIN, LOW);
    delay(500);  // Wait 500ms
}

