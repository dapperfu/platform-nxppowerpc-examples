# Arduino Framework Examples for DEVKIT-MPC5744P

Arduino-style programming examples for the DEVKIT-MPC5744P development board, built on top of FreeRTOS.

## Available Examples

### 1. arduino-blink
**Simple LED Blink**
- Basic Arduino programming
- LED control using `pinMode()`, `digitalWrite()`, and `delay()`
- FreeRTOS integration

**Learn**: Basic Arduino API usage

### 2. arduino-digital-io
**Digital Input/Output**
- Button reading with pull-up/pull-down
- LED control based on button state
- Pulse measurement examples

**Learn**: Digital I/O, input modes, debouncing

### 3. arduino-can-example
**CAN Bus Communication**
- CAN initialization and configuration
- Transmit periodic CAN messages
- Receive and process CAN messages
- Uses CAN1 on PA14/PA15

**Learn**: CAN communication, message filtering

### 4. arduino-multitask
**FreeRTOS Multi-Tasking**
- Arduino `loop()` as a FreeRTOS task
- Additional FreeRTOS tasks
- Task synchronization with mutexes
- Priority-based scheduling

**Learn**: FreeRTOS tasks, mutexes, task priorities

### 5. arduino-can-ethernet
**CAN and Ethernet (Demo)**
- Combined CAN and Ethernet example
- Note: Ethernet not available on 144 LQFP package
- Demonstrates both APIs together

**Learn**: Multiple peripheral libraries

## Building Examples

Each example can be built independently:

```bash
cd <example-directory>
pio run -e devkit-mpc5744
```

## Hardware Requirements

- **DEVKIT-MPC5744P** development board
- **CAN Transceiver** (for CAN examples)
- **LEDs and Buttons** (for I/O examples)

## Framework Features

### Arduino APIs Supported

- **Digital I/O**: `pinMode()`, `digitalWrite()`, `digitalRead()`
- **Timing**: `delay()`, `delayMicroseconds()`, `millis()`, `micros()`
- **Pulse**: `pulseIn()`, `pulseInLong()`
- **CAN**: `CAN.begin()`, `CAN.write()`, `CAN.read()`, `CAN.available()`
- **Ethernet**: `Ethernet.begin()`, `Ethernet.localIP()` (256 MAPBGA only)

### FreeRTOS Integration

- Arduino `setup()` and `loop()` run in a FreeRTOS task
- Can create additional FreeRTOS tasks
- Thread-safe operations with mutexes
- Priority-based task scheduling

## Quick Start

1. **Choose an example** based on what you want to learn
2. **Review the code** in `src/main.cpp`
3. **Adjust pin numbers** if needed for your hardware
4. **Build and flash** to your board

## Pin Mapping

Arduino pin numbers map directly to SIUL2 pad indices:

- Pin 0-15: PA0-PA15
- Pin 16-31: PB0-PB15
- Pin 32-47: PC0-PC15
- Pin 48-63: PD0-PD15
- Pin 64-79: PE0-PE15
- etc.

See individual example READMEs for specific pin configurations.

## Documentation

Each example includes:
- **README.md**: Overview, hardware setup, customization
- **platformio.ini**: Build configuration
- **src/main.cpp**: Source code with comments

## Notes

- All examples use FreeRTOS for multi-tasking
- `delay()` uses `vTaskDelay()` internally
- CAN examples use CAN1 on PA14/PA15 (DEVKIT-MPC5744P pinout)
- Ethernet is only available on 257 MAPBGA package (not on standard DEVKIT-MPC5744P)

## References

- [DEVKIT-MPC5744P Quick Start Guide](https://www.nxp.com/docs/en/quick-reference-guide/MPC5744P-DEV-KIT-REVB-QSG.pdf)
- [Arduino Core Documentation](../platform-nxppowerpc/README.md)

