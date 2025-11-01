# Arduino Multi-Task Example for DEVKIT-MPC5744P

Example demonstrating FreeRTOS multi-tasking alongside Arduino loop() function.

## Features

- **Arduino loop()**: Runs as a FreeRTOS task (priority 1)
- **Additional FreeRTOS Tasks**: Custom tasks created in setup()
- **Task Synchronization**: Mutex-protected shared variables
- **Different Task Priorities**: Demonstrates priority-based scheduling

## Task Overview

1. **Arduino loop() task**:
   - Priority: 1 (lowest)
   - Blinks LED1 at 1Hz (500ms on/off)
   - Reads shared counter

2. **FastBlink task**:
   - Priority: 2 (higher)
   - Blinks LED2 at 5Hz (100ms on/off)
   - Runs independently

3. **Counter task**:
   - Priority: 2 (higher)
   - Increments shared counter every 500ms
   - Uses mutex for thread-safe access

## Hardware

- DEVKIT-MPC5744P development board
- LED1: Connected to LED_BUILTIN (or configured pin)
- LED2: Connected to configured GPIO pin (adjust `LED2_PIN` in code)

## Building

```bash
cd arduino-multitask
pio run -e devkit-mpc5744
```

## Behavior

- **LED1**: Blinks slowly (1Hz) - controlled by Arduino loop()
- **LED2**: Blinks quickly (5Hz) - controlled by FreeRTOS task
- **Shared Counter**: Incremented by counter task, read by loop()
- **Task Scheduling**: Higher priority tasks preempt lower priority ones

## Customization

### Adjust Pin Numbers

Edit `src/main.cpp`:
```cpp
#define LED1_PIN  LED_BUILTIN  // Change to specific pin
#define LED2_PIN  43           // Change to your GPIO pin
```

### Change Task Priorities

```cpp
xTaskCreate(..., 2, ...);  // Change priority (1-4, higher = more priority)
```

### Modify Task Behavior

Edit the task functions (`vFastBlinkTask`, `vCounterTask`) to:
- Change blink rates
- Add more functionality
- Create additional tasks

## Notes

- Arduino `delay()` uses `vTaskDelay()` internally
- FreeRTOS tasks use `vTaskDelay()` directly
- Mutex ensures thread-safe access to shared variables
- Tasks with higher priority can preempt lower priority tasks

