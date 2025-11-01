/*
 * setup() and loop() - Arduino CAN and Ethernet Example for DEVKIT-MPC5744P
 * 
 * This example demonstrates:
 * - Arduino-style CAN communication
 * - Arduino-style Ethernet initialization
 * - FreeRTOS integration
 * 
 * Note: In Arduino framework, users provide setup() and loop() functions.
 * The framework provides main() which initializes FreeRTOS and creates the Arduino task.
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>
#include <CAN.h>
#include <Ethernet.h>

// MAC address for Ethernet (should be unique for your board)
uint8_t mac[] = {0x00, 0x04, 0x9F, 0x00, 0x00, 0x01};

// IP address configuration (static)
uint8_t ip[] = {192, 168, 1, 100};
uint8_t subnet[] = {255, 255, 255, 0};
uint8_t gateway[] = {192, 168, 1, 1};

// CAN message counter
uint32_t can_message_count = 0;

void setup(void)
{
    // Initialize serial communication (if available)
    // Note: Serial implementation would need to be added separately
    
    // Initialize CAN bus at 500 kbps
    // DEVKIT-MPC5744P uses CAN1 on PA14 (TX, J2-18) and PA15 (RX, J2-20)
    if (CAN.begin(500000)) {
        // CAN initialized successfully
        // Set filter to accept all messages (0x0 ID with 0x7FF mask for standard IDs)
        CAN.setFilter(0x0, 0x7FF);
    } else {
        // CAN initialization failed
        // Error handling
    }
    
    // Initialize Ethernet with MAC address
    // NOTE: DEVKIT-MPC5744P (144 LQFP) does NOT have ENET peripheral
    // Only 257 MAPBGA package has ENET support
    // This code is included for demonstration but won't work on standard board
    #ifdef HAS_ENET
    if (Ethernet.begin(mac) == 1) {
        // Ethernet initialized successfully
        // Optionally set static IP
        Ethernet.setIPAddress(ip);
        Ethernet.setSubnetMask(subnet);
        Ethernet.setGatewayIP(gateway);
    } else {
        // Ethernet initialization failed
        // Error handling
    }
    #else
    // Ethernet not available on this package variant
    #endif
    
    // Configure LED pin (example - adjust pin number for your board)
    pinMode(LED_BUILTIN, OUTPUT);
    
    // Print status
    // Serial.println("Arduino CAN and Ethernet Example Started");
}

void loop(void)
{
    // Blink LED
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);
    digitalWrite(LED_BUILTIN, LOW);
    delay(500);
    
    // CAN transmit example
    // Send a message every 2 seconds
    static unsigned long last_can_tx = 0;
    unsigned long now = millis();
    
    if (now - last_can_tx >= 2000) {
        last_can_tx = now;
        
        // Prepare CAN message data
        uint8_t can_data[8];
        can_data[0] = (can_message_count >> 24) & 0xFF;
        can_data[1] = (can_message_count >> 16) & 0xFF;
        can_data[2] = (can_message_count >> 8) & 0xFF;
        can_data[3] = can_message_count & 0xFF;
        can_data[4] = 'H';
        can_data[5] = 'e';
        can_data[6] = 'l';
        can_data[7] = 'o';
        
        // Send CAN message with ID 0x123
        if (CAN.write(0x123, can_data, 8)) {
            can_message_count++;
        }
    }
    
    // CAN receive example
    if (CAN.available()) {
        uint32_t rx_id;
        uint8_t rx_data[8];
        uint8_t rx_length;
        
        if (CAN.read(&rx_id, rx_data, &rx_length)) {
            // Message received successfully
            // Process received data here
            // Serial.print("CAN RX ID: 0x");
            // Serial.println(rx_id, HEX);
        }
    }
    
    // Ethernet status check
    // NOTE: DEVKIT-MPC5744P (144 LQFP) does NOT have ENET peripheral
    #ifdef HAS_ENET
    EthernetLinkStatus link_status = Ethernet.linkStatus();
    if (link_status == EthernetLinkOn) {
        // Link is up
        IPAddress local_ip = Ethernet.localIP();
        // Serial.print("Ethernet IP: ");
        // Serial.print(local_ip.octet[0]);
        // Serial.print(".");
        // Serial.print(local_ip.octet[1]);
        // Serial.print(".");
        // Serial.print(local_ip.octet[2]);
        // Serial.print(".");
        // Serial.println(local_ip.octet[3]);
    } else if (link_status == EthernetLinkOff) {
        // Link is down
    } else {
        // No hardware
    }
    
    // Maintain Ethernet (for DHCP, if implemented)
    Ethernet.maintain();
    #endif
}

