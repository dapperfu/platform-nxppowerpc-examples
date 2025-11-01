# Arduino Digital I/O Example for DEVKIT-MPC5744P

Digital input/output example using Arduino-style APIs.

## Features

- **Digital Output**: Control LEDs or other digital outputs
- **Digital Input**: Read button states or digital sensors
- **Pull-up/Pull-down**: Configure input pull resistors
- **Pulse Measurement**: Measure pulse widths (optional example code)

## Hardware Requirements

- DEVKIT-MPC5744P development board
- LED connected to GPIO pin
- Push button connected to GPIO pin (DEVKIT-MPC5744P has 2 user buttons)

## Pin Configuration

**Current Configuration** (adjust in code):
- `LED_PIN`: LED_BUILTIN (default, adjust as needed)
- `BUTTON_PIN`: Pin 3 (example, adjust based on your hardware)

**DEVKIT-MPC5744P User Buttons**:
- SW3: Reset button
- SW4: Bootloader entry button (or user button depending on configuration)

## Building

```bash
cd arduino-digital-io
pio run -e devkit-mpc5744
```

## Behavior

**Default Example**:
- LED turns ON when button is pressed
- LED turns OFF when button is released

**Alternative Examples** (in code comments):
1. **Pulse Measurement**: Measures pulse width and controls LED accordingly
2. **Toggle on Press**: Toggles LED state on button press

## Input Modes

### INPUT (no pull)
```cpp
pinMode(BUTTON_PIN, INPUT);
```
- No internal pull resistor
- Requires external pull-up or pull-down

### INPUT_PULLUP
```cpp
pinMode(BUTTON_PIN, INPUT_PULLUP);
```
- Internal pull-up enabled
- Pin reads HIGH when not pressed
- Pin reads LOW when pressed (connected to GND)

### INPUT_PULLDOWN
```cpp
pinMode(BUTTON_PIN, INPUT_PULLDOWN);
```
- Internal pull-down enabled
- Pin reads LOW when not pressed
- Pin reads HIGH when pressed (connected to VCC)

## Customization

### Change Pin Numbers

Edit `src/main.cpp`:
```cpp
#define LED_PIN     43   // Example: PC11 (pad index 43)
#define BUTTON_PIN  3    // Example: PA3 (pad index 3)
```

**Pin Index Reference**:
- PA0-PA15: 0-15
- PB0-PB15: 16-31
- PC0-PC15: 32-47
- PD0-PD15: 48-63
- PE0-PE15: 64-79
- etc.

### Add More LEDs/Buttons

```cpp
#define LED2_PIN    44
#define BUTTON2_PIN 4

void setup(void) {
    pinMode(LED2_PIN, OUTPUT);
    pinMode(BUTTON2_PIN, INPUT_PULLUP);
}

void loop(void) {
    // Control multiple LEDs/buttons
    digitalWrite(LED_PIN, digitalRead(BUTTON_PIN) == LOW ? HIGH : LOW);
    digitalWrite(LED2_PIN, digitalRead(BUTTON2_PIN) == LOW ? HIGH : LOW);
}
```

## Notes

- `digitalRead()` and `digitalWrite()` use SIUL2 registers directly
- Input pins support pull-up and pull-down configuration
- Software debouncing is simple (delay-based) - for production, use hardware or better debouncing algorithms
- `pulseIn()` measures pulse width in microseconds

