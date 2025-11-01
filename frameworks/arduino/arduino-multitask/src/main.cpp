/*
 * Arduino Multi-Task Example for DEVKIT-MPC5744P
 * 
 * This example demonstrates:
 * - Arduino loop() running as a FreeRTOS task
 * - Additional FreeRTOS tasks created alongside Arduino
 * - Task synchronization and communication
 * - Shared resources with proper protection
 * 
 * Hardware: DEVKIT-MPC5744P
 * - Multiple GPIO pins for LEDs or other outputs
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// Pin definitions (adjust for your hardware)
#define LED1_PIN  LED_BUILTIN
#define LED2_PIN  43  // Example: PC11 (adjust based on your board)

// Shared variable (protected by mutex)
static uint32_t shared_counter = 0;
static SemaphoreHandle_t counter_mutex = NULL;

// FreeRTOS task functions
void vFastBlinkTask(void *pvParameters);
void vCounterTask(void *pvParameters);

void setup(void)
{
    // Initialize pins
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);
    
    // Create mutex for shared counter
    counter_mutex = xSemaphoreCreateMutex();
    if (counter_mutex == NULL) {
        // Failed to create mutex - indicate error
        while (1) {
            digitalWrite(LED1_PIN, HIGH);
            delay(50);
            digitalWrite(LED1_PIN, LOW);
            delay(50);
        }
    }
    
    // Create FreeRTOS task 1: Fast blink (every 100ms)
    xTaskCreate(
        vFastBlinkTask,        // Task function
        "FastBlink",          // Task name
        128,                  // Stack size
        NULL,                 // Parameters
        2,                    // Priority (higher than Arduino loop)
        NULL                  // Task handle
    );
    
    // Create FreeRTOS task 2: Counter task (every 500ms)
    xTaskCreate(
        vCounterTask,         // Task function
        "Counter",           // Task name
        128,                  // Stack size
        NULL,                 // Parameters
        2,                    // Priority (higher than Arduino loop)
        NULL                  // Task handle
    );
    
    // Flash LEDs to indicate setup complete
    for (int i = 0; i < 5; i++) {
        digitalWrite(LED1_PIN, HIGH);
        digitalWrite(LED2_PIN, HIGH);
        delay(100);
        digitalWrite(LED1_PIN, LOW);
        digitalWrite(LED2_PIN, LOW);
        delay(100);
    }
}

void loop(void)
{
    // Arduino loop runs at lower priority than FreeRTOS tasks
    // This task blinks LED1 at 1Hz (slow)
    
    digitalWrite(LED1_PIN, HIGH);
    delay(500);
    digitalWrite(LED1_PIN, LOW);
    delay(500);
    
    // Read shared counter (with mutex protection)
    if (xSemaphoreTake(counter_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        uint32_t count = shared_counter;
        xSemaphoreGive(counter_mutex);
        
        // Use count value (example: change blink pattern based on count)
        // In this example, we just continue normal operation
    }
}

// FreeRTOS Task 1: Fast blink LED2
void vFastBlinkTask(void *pvParameters)
{
    (void)pvParameters;  // Suppress unused parameter warning
    
    for (;;) {
        digitalWrite(LED2_PIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(100));  // 100ms delay
        
        digitalWrite(LED2_PIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(100));  // 100ms delay
    }
}

// FreeRTOS Task 2: Increment shared counter
void vCounterTask(void *pvParameters)
{
    (void)pvParameters;  // Suppress unused parameter warning
    
    for (;;) {
        // Increment shared counter with mutex protection
        if (xSemaphoreTake(counter_mutex, portMAX_DELAY) == pdTRUE) {
            shared_counter++;
            xSemaphoreGive(counter_mutex);
        }
        
        // Wait 500ms before next increment
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

