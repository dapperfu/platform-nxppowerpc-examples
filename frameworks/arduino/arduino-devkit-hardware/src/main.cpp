/*
 * Arduino DEVKIT-MPC5744P Hardware Example
 * 
 * This example demonstrates:
 * - Reading potentiometer on PE12 (ADC1 Channel 6)
 * - Reading user switches SW1 (PF12) and SW2 (PF13)
 * - Controlling RGB LED: PC11 (Red), PC12 (Green), PC13 (Blue/D7)
 * 
 * Hardware: DEVKIT-MPC5744P
 * - Potentiometer: PE12 (ADC1 Channel 6)
 * - User Switch 1: PF12
 * - User Switch 2: PF13
 * - RGB LED: PC11 (Red), PC12 (Green), PC13 (Blue/D7)
 * 
 * Note: LEDs are active LOW (0 = ON, 1 = OFF)
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>

// Pin definitions (pad indices)
#define POT_PIN      76   // PE12 - Potentiometer (ADC1 Channel 6)
#define SW1_PIN      92   // PF12 - User Switch 1
#define SW2_PIN      93   // PF13 - User Switch 2
#define LED_RED      43   // PC11 - Red LED
#define LED_GREEN    44   // PC12 - Green LED
#define LED_BLUE     45   // PC13 - Blue LED (D7)

// State variables
static bool led_red_user_control = false;   // User has overridden Red LED via switch
static bool led_red_user_state = false;     // User-controlled state
static bool led_blue_user_control = false;  // User has overridden Blue LED via switch
static bool led_blue_user_state = false;    // User-controlled state

void setup(void)
{
    // Configure user switches as inputs with pull-up
    // Switches read LOW when pressed, HIGH when not pressed
    pinMode(SW1_PIN, INPUT_PULLUP);
    pinMode(SW2_PIN, INPUT_PULLUP);
    
    // Configure LEDs as outputs
    // LEDs are active LOW: digitalWrite(LOW) turns ON, digitalWrite(HIGH) turns OFF
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);
    
    // Turn off all LEDs initially (HIGH = OFF for active-low LEDs)
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, HIGH);
    
    // Initialize ADC by reading potentiometer (configures ADC on first read)
    // This ensures ADC is ready before main loop
    analogRead(POT_PIN);
    
    // Flash all LEDs 3 times to indicate setup complete
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_RED, LOW);    // ON
        digitalWrite(LED_GREEN, LOW);  // ON
        digitalWrite(LED_BLUE, LOW);   // ON
        delay(200);
        digitalWrite(LED_RED, HIGH);   // OFF
        digitalWrite(LED_GREEN, HIGH); // OFF
        digitalWrite(LED_BLUE, HIGH);  // OFF
        delay(200);
    }
}

void loop(void)
{
    // Read potentiometer value (0-1023, scaled from 12-bit ADC)
    int pot_value = analogRead(POT_PIN);
    
    // Read switch states (LOW = pressed, HIGH = not pressed)
    int sw1_state = digitalRead(SW1_PIN);
    int sw2_state = digitalRead(SW2_PIN);
    
    // Control LEDs based on potentiometer value (if not user-controlled)
    // Divide pot range into 4 zones for different LED patterns
    if (!led_red_user_control) {
        // Pot controls Red LED
        if (pot_value < 512) {
            // Zone 1-2 (0-511): Red LED ON
            digitalWrite(LED_RED, LOW);    // ON
        } else {
            // Zone 3-4 (512-1023): Red LED OFF
            digitalWrite(LED_RED, HIGH);   // OFF
        }
    } else {
        // User controls Red LED (switch override)
        digitalWrite(LED_RED, led_red_user_state ? LOW : HIGH);
    }
    
    // Green LED always controlled by potentiometer (no switch override)
    if (pot_value >= 256 && pot_value < 768) {
        // Zone 2-3 (256-767): Green LED ON
        digitalWrite(LED_GREEN, LOW);  // ON
    } else {
        // Zone 1 (0-255) or Zone 4 (768-1023): Green LED OFF
        digitalWrite(LED_GREEN, HIGH); // OFF
    }
    
    // Blue LED controlled by pot (if not user-controlled)
    if (!led_blue_user_control) {
        // Pot controls Blue LED
        if (pot_value >= 512) {
            // Zone 3-4 (512-1023): Blue LED ON
            digitalWrite(LED_BLUE, LOW);  // ON
        } else {
            // Zone 1-2 (0-511): Blue LED OFF
            digitalWrite(LED_BLUE, HIGH); // OFF
        }
    } else {
        // User controls Blue LED (switch override)
        digitalWrite(LED_BLUE, led_blue_user_state ? LOW : HIGH);
    }
    
    // Handle switch presses (toggle user control)
    static int last_sw1_state = HIGH;
    static int last_sw2_state = HIGH;
    
    // SW1: Toggle Red LED user control
    if (sw1_state == LOW && last_sw1_state == HIGH) {
        // Switch 1 was just pressed (rising edge to falling edge)
        led_red_user_control = !led_red_user_control;
        if (led_red_user_control) {
            led_red_user_state = !led_red_user_state;
            digitalWrite(LED_RED, led_red_user_state ? LOW : HIGH);
        }
        delay(50);  // Debounce delay
    }
    last_sw1_state = sw1_state;
    
    // SW2: Toggle Blue LED (D7) user control
    if (sw2_state == LOW && last_sw2_state == HIGH) {
        // Switch 2 was just pressed
        led_blue_user_control = !led_blue_user_control;
        if (led_blue_user_control) {
            led_blue_user_state = !led_blue_user_state;
            digitalWrite(LED_BLUE, led_blue_user_state ? LOW : HIGH);
        }
        delay(50);  // Debounce delay
    }
    last_sw2_state = sw2_state;
    
    // Small delay to reduce CPU usage
    delay(10);
}

