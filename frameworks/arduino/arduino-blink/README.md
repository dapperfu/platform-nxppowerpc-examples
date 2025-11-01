# Arduino Blink Example for DEVKIT-MPC5744P

Simple LED blink example using Arduino-style APIs on FreeRTOS.

## Features

- **Arduino-style API**: Uses `pinMode()`, `digitalWrite()`, and `delay()`
- **FreeRTOS Integration**: Runs on top of FreeRTOS for multi-tasking support
- **Simple Blink**: Blinks LED at 1Hz (500ms on, 500ms off)

## Hardware

- DEVKIT-MPC5744P development board
- LED connected to GPIO pin (adjust `LED_BUILTIN` or use specific pin number)

## Building

```bash
cd arduino-blink
pio run -e devkit-mpc5744
```

## Configuration

Edit `src/main.cpp` to use a specific GPIO pin:

```cpp
// Instead of LED_BUILTIN, use a specific pin number
// Example pin numbers from DEVKIT-MPC5744P:
// PC11, PC10, PC14, etc. (use pad index directly)
pinMode(PC11, OUTPUT);  // Use PC11 pin (pad index 43)
digitalWrite(PC11, HIGH);
```

## Notes

- `delay()` uses FreeRTOS `vTaskDelay()` internally
- `millis()` returns FreeRTOS tick count
- The Arduino `loop()` function runs in a FreeRTOS task

