# Arduino CAN and Ethernet Example for DEVKIT-MPC5744P

This example demonstrates using Arduino-style APIs for CAN and Ethernet communication on the DEVKIT-MPC5744P development board.

## Important Note on Ethernet

**The DEVKIT-MPC5744P (144 LQFP package) does NOT include an Ethernet peripheral.** Only the 257 MAPBGA package variant has ENET support. The Ethernet code in this example is included for demonstration purposes but will not have hardware support on the standard DEVKIT-MPC5744P board.

For CAN communication, the example uses **CAN1 on PA14/PA15** (J2-18/J2-20) as per the board pinout.

## Features

- **Arduino-style CAN API**: Simple CAN communication using `CAN.begin()`, `CAN.write()`, `CAN.read()`
- **Arduino-style Ethernet API**: Ethernet initialization and status checking using `Ethernet.begin()`, `Ethernet.localIP()` (Note: Ethernet not available on 144 LQFP package)
- **FreeRTOS Integration**: Runs on top of FreeRTOS for multi-tasking support
- **Logical Naming**: Clear, descriptive function names following Arduino conventions

## Hardware Requirements

- DEVKIT-MPC5744P development board
- CAN transceiver (for CAN communication testing)
- Ethernet PHY connection (for Ethernet testing)

## Building

```bash
cd arduino-can-ethernet
pio run -e devkit-mpc5744
```

## Usage

The example:

1. Initializes CAN bus at 500 kbps
2. Initializes Ethernet with a MAC address
3. Blinks the built-in LED
4. Sends CAN messages every 2 seconds
5. Checks for received CAN messages
6. Monitors Ethernet link status

## Configuration

Edit `src/main.cpp` to customize:

- MAC address: Change `mac[]` array
- IP address: Change `ip[]`, `subnet[]`, `gateway[]` arrays
- CAN baudrate: Change `CAN.begin(500000)` parameter
- CAN message ID: Change `0x123` in `CAN.write()` call

## Notes

- This example uses CAN_2 module for DEVKIT-MPC5744P (default configuration)
- Ethernet initialization is simplified - full implementation would require ENET module configuration
- Serial communication is commented out (Serial library implementation needed separately)

