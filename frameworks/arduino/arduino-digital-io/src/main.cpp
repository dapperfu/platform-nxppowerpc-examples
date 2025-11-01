/*
 * Arduino Digital I/O Example for DEVKIT-MPC5744P
 * 
 * This example demonstrates:
 * - Digital output: LED control
 * - Digital input: Button reading
 * - Input pull-up/pull-down configuration
 * - Pulse measurement
 * 
 * Hardware: DEVKIT-MPC5744P
 * - LED: Connected to GPIO pin (adjust LED_PIN)
 * - Button: Connected to GPIO pin (adjust BUTTON_PIN)
 * 
 * Note: DEVKIT-MPC5744P has 2 user push-button switches
 * Adjust pin numbers based on your actual hardware connections
 * 
 * Copyright 2014-present PlatformIO
 */

#include <Arduino.h>

// Pin definitions (adjust based on your hardware)
// These are example pad indices - adjust for your specific board layout
#define LED_PIN     LED_BUILTIN  // LED output pin
#define BUTTON_PIN  3           // Button input pin (example: PA3, adjust as needed)

void setup(void)
{
    // Configure LED pin as output
    pinMode(LED_PIN, OUTPUT);
    
    // Configure button pin as input with pull-up
    // When button is not pressed, pin reads HIGH
    // When button is pressed, pin reads LOW (pulled to GND)
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    // Alternatively, you can use:
    // pinMode(BUTTON_PIN, INPUT);           // No pull-up/pull-down
    // pinMode(BUTTON_PIN, INPUT_PULLDOWN); // Pull-down (pin LOW when not pressed)
}

void loop(void)
{
    // Read button state
    int button_state = digitalRead(BUTTON_PIN);
    
    // If button is pressed (LOW with pull-up), turn LED on
    if (button_state == LOW) {
        digitalWrite(LED_PIN, HIGH);
    } else {
        digitalWrite(LED_PIN, LOW);
    }
    
    // Small delay to debounce button (simple software debounce)
    delay(10);
}

/*
 * Alternative example: Pulse measurement
 * Uncomment to measure pulse width on a pin
 */
/*
void loop(void)
{
    // Measure pulse width on BUTTON_PIN
    // Waits for rising edge, then measures until falling edge
    unsigned long pulse_width = pulseIn(BUTTON_PIN, HIGH, 1000000); // 1 second timeout
    
    if (pulse_width > 0) {
        // Pulse detected
        // pulse_width is in microseconds
        digitalWrite(LED_PIN, HIGH);
        delay(pulse_width / 1000);  // Convert to milliseconds for delay
        digitalWrite(LED_PIN, LOW);
    } else {
        // Timeout - no pulse detected
        digitalWrite(LED_PIN, LOW);
    }
}
*/

/*
 * Alternative example: Toggle LED on button press
 * Uncomment to toggle LED state on button press
 */
/*
static bool led_state = false;
static int last_button_state = HIGH;

void loop(void)
{
    int button_state = digitalRead(BUTTON_PIN);
    
    // Detect button press (falling edge)
    if (button_state == LOW && last_button_state == HIGH) {
        // Button was just pressed
        led_state = !led_state;  // Toggle LED state
        digitalWrite(LED_PIN, led_state ? HIGH : LOW);
    }
    
    last_button_state = button_state;
    delay(10);  // Debounce delay
}
*/

