# Arduino DEVKIT-MPC5744P Hardware Example

Complete hardware interaction example demonstrating potentiometer reading, user switch inputs, and RGB LED control.

## Features

- **Analog Input**: Read potentiometer value on PE12 (ADC1 Channel 6)
- **Digital Input**: Read user switches SW1 (PF12) and SW2 (PF13)
- **Digital Output**: Control RGB LED (PC11=Red, PC12=Green, PC13=Blue/D7)
- **Interactive Control**: LEDs respond to potentiometer and switch inputs

## Hardware Connections

### DEVKIT-MPC5744P On-Board Hardware

- **Potentiometer**: Connected to PE12 (ADC1 Channel 6)
- **User Switch 1**: PF12
- **User Switch 2**: PF13
- **RGB LED**:
  - PC11: Red component
  - PC12: Green component
  - PC13: Blue component (also D7 on Arduino pinout)

### Pin Mapping

| Function | Pin | Pad Index | Notes |
|----------|-----|-----------|-------|
| Potentiometer | PE12 | 76 | ADC1 Channel 6 |
| User Switch 1 | PF12 | 92 | Active LOW when pressed |
| User Switch 2 | PF13 | 93 | Active LOW when pressed |
| Red LED | PC11 | 43 | Active LOW (0=ON, 1=OFF) |
| Green LED | PC12 | 44 | Active LOW (0=ON, 1=OFF) |
| Blue LED | PC13 | 45 | Active LOW (0=ON, 1=OFF), D7 |

## Building

```bash
cd arduino-devkit-hardware
pio run -e devkit-mpc5744
```

## Behavior

### Potentiometer Control (PE12)

The potentiometer reading (0-1023) controls LED patterns:
- **Zone 1 (0-255)**: Red LED on, Green off, Blue off
- **Zone 2 (256-511)**: Red LED on, Green on, Blue off
- **Zone 3 (512-767)**: Red LED off, Green on, Blue on
- **Zone 4 (768-1023)**: Red LED off, Green off, Blue on

### Switch Control

- **SW1 (PF12)**: Toggles Red LED user control
  - Press to toggle between potentiometer control and manual control
  - When manual control is enabled, LED state toggles
  - Each press alternates between automatic (pot) and manual (toggle) modes
  
- **SW2 (PF13)**: Toggles Blue LED (D7) user control
  - Same behavior as SW1 but for Blue LED
  - Controls Blue LED (D7 on Arduino pinout)

### LED Control Modes

- **Automatic Mode**: LEDs controlled by potentiometer value
- **Manual Mode**: LEDs controlled by switch presses (overrides potentiometer)
- **Green LED**: Always controlled by potentiometer (no switch override)

### LED States

- LEDs are **active LOW** (0 = ON, 1 = OFF)
- Initial state: All LEDs off
- Setup indication: All LEDs flash 3 times on startup

## Example Code Structure

```cpp
// Read analog input
int pot_value = analogRead(POT_PIN);  // Returns 0-1023

// Read digital inputs
int sw1 = digitalRead(SW1_PIN);  // LOW = pressed, HIGH = not pressed
int sw2 = digitalRead(SW2_PIN);  // LOW = pressed, HIGH = not pressed

// Control LEDs (active LOW)
digitalWrite(LED_RED, LOW);   // Turn ON
digitalWrite(LED_RED, HIGH);  // Turn OFF
```

## Customization

### Change LED Behavior

Edit `src/main.cpp` to modify how LEDs respond:

```cpp
// Example: Make Green LED pulse based on pot value
if (pot_value > 512) {
    // Brightness based on pot (simple PWM simulation)
    digitalWrite(LED_GREEN, LOW);
    delay(pot_value / 4);
    digitalWrite(LED_GREEN, HIGH);
    delay((1023 - pot_value) / 4);
}
```

### Add More Switch Actions

```cpp
// Example: Long press detection
static unsigned long sw1_press_time = 0;
if (sw1_state == LOW && sw1_press_time == 0) {
    sw1_press_time = millis();
} else if (sw1_state == HIGH && sw1_press_time > 0) {
    unsigned long press_duration = millis() - sw1_press_time;
    if (press_duration > 1000) {
        // Long press detected
    }
    sw1_press_time = 0;
}
```

## Notes

- **ADC Resolution**: 12-bit ADC (0-4095) scaled to 10-bit (0-1023) for Arduino compatibility
- **Active-Low LEDs**: LEDs turn ON when pin is LOW, OFF when HIGH
- **Switch Debouncing**: Simple software debouncing with delays
- **ADC Initialization**: ADC is initialized automatically on first `analogRead()` call
- **Potentiometer**: PE12 is connected to ADC1 Channel 6 on DEVKIT-MPC5744P

## Troubleshooting

**LEDs not working:**
- Check that pins PC11, PC12, PC13 are configured correctly
- Remember LEDs are active LOW (LOW = ON)

**Potentiometer reads 0:**
- Verify ADC is initialized (first analogRead() call initializes it)
- Check that PE12 is properly connected
- Ensure ADC clock is configured

**Switches not responding:**
- Verify pull-up configuration (INPUT_PULLUP mode)
- Check for proper debouncing
- Ensure switches are connected to PF12 and PF13

