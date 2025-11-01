/*
 * Arduino CAN Example for DEVKIT-MPC5744P
 * 
 * This example demonstrates CAN bus communication:
 * - Initialize CAN bus at 500 kbps
 * - Transmit periodic CAN messages
 * - Receive and process CAN messages
 * - FreeRTOS multi-tasking support
 * 
 * Hardware: DEVKIT-MPC5744P
 * - CAN1 on PA14 (TX, J2-18) and PA15 (RX, J2-20)
 * - Requires CAN transceiver for external communication
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>
#include <CAN.h>

// CAN message counter
static uint32_t tx_count = 0;
static uint32_t rx_count = 0;

void setup(void)
{
    // Initialize LED pin as output (for status indication)
    pinMode(LED_BUILTIN, OUTPUT);
    
    // Initialize CAN bus at 500 kbps
    // DEVKIT-MPC5744P uses CAN1 on PA14/PA15
    if (CAN.begin(500000)) {
        // Successfully initialized
        // Set filter to accept all standard CAN IDs (0x0 with mask 0x7FF)
        CAN.setFilter(0x0, 0x7FF);
        
        // Blink LED 3 times to indicate CAN ready
        for (int i = 0; i < 3; i++) {
            digitalWrite(LED_BUILTIN, HIGH);
            delay(100);
            digitalWrite(LED_BUILTIN, LOW);
            delay(100);
        }
    } else {
        // CAN initialization failed
        // Flash LED rapidly to indicate error
        while (1) {
            digitalWrite(LED_BUILTIN, HIGH);
            delay(50);
            digitalWrite(LED_BUILTIN, LOW);
            delay(50);
        }
    }
}

void loop(void)
{
    // Transmit CAN message every 1 second
    static unsigned long last_tx_time = 0;
    unsigned long now = millis();
    
    if (now - last_tx_time >= 1000) {
        last_tx_time = now;
        
        // Prepare CAN message data
        uint8_t tx_data[8];
        tx_data[0] = (tx_count >> 24) & 0xFF;
        tx_data[1] = (tx_count >> 16) & 0xFF;
        tx_data[2] = (tx_count >> 8) & 0xFF;
        tx_data[3] = tx_count & 0xFF;
        tx_data[4] = 'H';
        tx_data[5] = 'e';
        tx_data[6] = 'l';
        tx_data[7] = 'l';
        
        // Send CAN message with ID 0x123
        if (CAN.write(0x123, tx_data, 8)) {
            tx_count++;
            // Brief LED flash on successful transmission
            digitalWrite(LED_BUILTIN, HIGH);
            delay(10);
            digitalWrite(LED_BUILTIN, LOW);
        }
    }
    
    // Check for received CAN messages
    if (CAN.available()) {
        uint32_t rx_id;
        uint8_t rx_data[8];
        uint8_t rx_length;
        
        if (CAN.read(&rx_id, rx_data, &rx_length)) {
            // Message received successfully
            rx_count++;
            
            // Process received message
            // Example: check if it's the expected format
            if (rx_length >= 4 && rx_data[4] == 'H') {
                // Valid message format detected
                // Long LED flash to indicate reception
                digitalWrite(LED_BUILTIN, HIGH);
                delay(100);
                digitalWrite(LED_BUILTIN, LOW);
            }
            
            // Note: In a real application, you would process the message data here
            // For example, update state variables, trigger actions, etc.
        }
    }
    
    // Yield to other FreeRTOS tasks
    delay(10);
}

