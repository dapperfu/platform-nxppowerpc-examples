# Arduino CAN Example for DEVKIT-MPC5744P

CAN bus communication example using Arduino-style APIs on FreeRTOS.

## Features

- **CAN Communication**: Transmit and receive CAN messages
- **Periodic Transmission**: Sends CAN message every 1 second
- **Message Reception**: Receives and processes incoming CAN messages
- **Status Indication**: LED flashes indicate CAN activity

## Hardware Requirements

- DEVKIT-MPC5744P development board
- CAN transceiver (for external CAN bus communication)
- CAN bus connection (to other CAN nodes or CAN analyzer)

## CAN Pin Configuration

- **CAN1_TX**: PA14 (J2-18) - Transmit pin
- **CAN1_RX**: PA15 (J2-20) - Receive pin

## Building

```bash
cd arduino-can-example
pio run -e devkit-mpc5744
```

## Usage

1. **Initialize CAN**: The example initializes CAN at 500 kbps
2. **Transmit**: Sends messages with ID 0x123 every second
3. **Receive**: Listens for CAN messages and processes them
4. **LED Indication**:
   - 3 quick blinks: CAN initialized successfully
   - Brief flash: Message transmitted
   - Long flash (100ms): Message received

## Message Format

**Transmitted Messages**:
- ID: 0x123
- Data: 8 bytes
  - Bytes 0-3: Message counter (32-bit)
  - Bytes 4-7: "Hell" (ASCII)

**Received Messages**:
- Accepts all standard CAN IDs (filter: 0x0, mask: 0x7FF)
- Processes messages with 'H' in byte 4

## Testing

### Loopback Test
For loopback testing, connect CAN_H to CAN_H and CAN_L to CAN_L through a transceiver, or use internal loopback mode (requires code modification).

### External Test
Connect to another CAN node or CAN analyzer:
- CAN_H to CAN_H
- CAN_L to CAN_L
- Common GND

## Customization

Edit `src/main.cpp` to:
- Change CAN baudrate: `CAN.begin(250000)` for 250 kbps
- Change message ID: Modify `0x123` in `CAN.write()`
- Adjust filter: Modify `CAN.setFilter(id, mask)`
- Change transmission period: Modify `1000` ms delay

