# NXP PowerPC VLE PlatformIO Examples

This repository contains example projects for the NXP PowerPC VLE PlatformIO platform.

## Prerequisites

- PlatformIO Core or PlatformIO IDE
- NXP PowerPC VLE PlatformIO platform installed (see platform repository)
- PowerPC EABI VLE toolchain (automatically installed or provided locally)

## Installation

**IMPORTANT:** You must install the platform first before building examples.

1. Install the platform from the main repository:
   ```bash
   pio platform install https://github.com/dapperfu/platform-nxppowerpc.git
   ```
   
   Verify installation:
   ```bash
   pio boards nxppowerpc
   ```
   
   You should see available boards listed (mpc5744p, mpc5748g, etc.).
   
   Or for local development:
   ```bash
   pio platform install /path/to/platform-nxppowerpc
   ```

2. Clone this examples repository:
   ```bash
   git clone https://github.com/dapperfu/platform-nxppowerpc-examples.git
   cd platform-nxppowerpc-examples
   ```
   
   Or using SSH:
   ```bash
   git clone git@github.com:dapperfu/platform-nxppowerpc-examples.git
   cd platform-nxppowerpc-examples
   ```

## Examples Taxonomy

Examples are organized in a hierarchical taxonomy structure:
- **Primary Level**: Board/Microcontroller (mpc5744p, mpc5748g, mpc5643l, mpc5646c, mpc5775k, frameworks)
- **Secondary Level**: Feature Category (basics, communication, timing, memory, power-management, safety, sensors, advanced)

### Repository Structure

```
platform-nxppowerpc-examples/
├── mpc5744p/              # MPC-5744P examples
│   ├── basics/            # Basic examples (hello-world, etc.)
│   ├── communication/     # CAN, UART, LIN, SPI, I2C
│   ├── timing/            # Timers, PWM, eTimer
│   ├── memory/            # Flash, DMA, eDMA
│   ├── power-management/  # Low power modes
│   ├── safety/            # FCCU, SMPU, register protection
│   └── sensors/           # ADC, temperature sensors
├── mpc5748g/              # MPC-5748G examples (same categories)
├── mpc5643l/              # MPC-5643L examples
│   └── advanced/          # Mixed VLE/BookE
├── mpc5646c/              # MPC-5646C examples
│   └── advanced/          # Mixed VLE/BookE multicore
├── mpc5775k/              # MPC-5775K examples
│   └── advanced/          # SPT1 examples
└── frameworks/            # Framework-specific examples
    ├── freertos/          # FreeRTOS examples
    └── baremetal/         # Baremetal examples
```

### MPC-5744P Examples

**Basics** (`mpc5744p/basics/`):
- **hello-world** - Simple Hello World example with LED usage
- **hello-world-pll** - Hello World with PLL clock configuration
- **hello-world-pll-interrupt** - Hello World with PLL and interrupts

**Communication** (`mpc5744p/communication/`):
- **flexcan-mpc5744p** - FlexCAN example
- **linflexd-uart-mpc5744p** - LINFlexD UART example
- **linflexd-lin-master-mpc5744p** - LINFlexD LIN Master example
- **linflexd-lin-slave-mpc5744p** - LINFlexD LIN Slave example
- **spi-mpc5744p** - SPI example
- **spi-dma-mpc5744p** - SPI with DMA example

**Timing** (`mpc5744p/timing/`):
- **etimer-mpc5744p** - eTimer example
- **etimer-freq-measurement-mpc5744p** - eTimer frequency measurement
- **sgen-flexpwm-mpc5744p** - Signal Generator FlexPWM example

**Memory** (`mpc5744p/memory/`):
- **edma-mpc5744p** - eDMA (enhanced Direct Memory Access) example
- **flash-ecc-error-injection-mpc5744p** - Flash ECC error injection example
- **xbic-dma-mpc5744p** - XBIC DMA example

**Power Management** (`mpc5744p/power-management/`):
- **lp-stop-mpc5744p** - Low Power STOP mode example

**Safety** (`mpc5744p/safety/`):
- **fccu-mpc5744p** - FCCU (Fault Collection and Control Unit) example
- **siul-registerprotection-mpc5744p** - SIUL Register Protection example

**Sensors** (`mpc5744p/sensors/`):
- **adc-mpc5744p** - ADC (Analog-to-Digital Converter) example
- **tsens-mpc5744p** - Temperature Sensor example

**Building MPC-5744P examples:**
```bash
cd mpc5744p/<category>/<example-name>
pio run -e mpc5744p
```

### MPC-5748G Examples

**Basics** (`mpc5748g/basics/`):
- **hello** - Simple LED blink example
- **hello-pll** - Hello World with PLL configuration
- **hello-pll-interrupt** - Hello World with PLL and interrupts
- **sema4** - Semaphore 4 example

**Communication** (`mpc5748g/communication/`):
- **flexcan-transmit** - FlexCAN transmit example
- **flexcan-receive** - FlexCAN receive example
- **flexcan-dma-receive** - FlexCAN DMA receive example
- **linflexd-uart** - LINFlexD UART example
- **linflexd-lin** - LINFlexD LIN example
- **spi** - SPI example
- **spi-dma** - SPI with DMA example
- **i2c** - I2C example
- **enet-rmii-udp** - Ethernet RMII UDP example

**Timing** (`mpc5748g/timing/`):
- **emios** - eMIOS example
- **bctu-pit-adc** - BCTU PIT ADC example

**Memory** (`mpc5748g/memory/`):
- **edma** - eDMA example
- **flash-rw** - Flash read/write example

**Power Management** (`mpc5748g/power-management/`):
- **lp-stop** - Low Power STOP mode example

**Safety** (`mpc5748g/safety/`):
- **reg-protection** - Register protection example
- **smpu** - SMPU (System Memory Protection Unit) example

**Sensors** (`mpc5748g/sensors/`):
- **adc** - ADC example

**Advanced** (`mpc5748g/advanced/`):
- **singleelf-mpc5748g** - Single ELF example

**Building MPC-5748G examples:**
```bash
cd mpc5748g/<category>/<example-name>
pio run -e mpc5748g
```

### MPC-5643L Examples

**Advanced** (`mpc5643l/advanced/`):
- **mixed-vle-booke-mpc5643l** - Mixed VLE/BookE code example

**Building MPC-5643L examples:**
```bash
cd mpc5643l/advanced/mixed-vle-booke-mpc5643l
pio run -e mpc5643l
```

### MPC-5646C Examples

**Advanced** (`mpc5646c/advanced/`):
- **mixed-vle-booke-mpc5646c** - Mixed VLE/BookE code example for multicore

**Building MPC-5646C examples:**
```bash
cd mpc5646c/advanced/mixed-vle-booke-mpc5646c
pio run -e mpc5646c
```

### MPC-5775K Examples

**Advanced** (`mpc5775k/advanced/`):
- **example-spt1-z4** - SPT1 example for MPC5775K with SET, ADD, LOOP instructions

**Building MPC-5775K examples:**
```bash
cd mpc5775k/advanced/example-spt1-z4
pio run -e mpc5775k
```

### Framework Examples

**FreeRTOS** (`frameworks/freertos/`):
- **freertos-blink** - FreeRTOS blink example (MPC-5748G/MPC-5748P)

**Building FreeRTOS examples:**
```bash
cd frameworks/freertos/freertos-blink
pio run -e mpc5748g
# or
pio run -e mpc5748p
```

**Note:** FreeRTOS examples require FreeRTOS to be placed in `lib/FreeRTOS/`. The framework will automatically detect and use it.

**Baremetal** (`frameworks/baremetal/`):
- **baremetal-blink** - Minimal baremetal LED blink example

**Building baremetal examples:**
```bash
cd frameworks/baremetal/baremetal-blink
pio run -e mpc5748g
```

## Supported Boards

- **NXP MPC-5748G**: 32-bit PowerPC e200z4 MCU, 120 MHz
- **NXP MPC-5748P**: 32-bit PowerPC e200z4 MCU, 120 MHz
- **NXP MPC-5744P**: 32-bit PowerPC e200z4 MCU, 160 MHz
- **NXP MPC-5643L**: 32-bit PowerPC e200z4 MCU, 120 MHz
- **NXP MPC-5646C**: 32-bit PowerPC e200z4 MCU, 120 MHz
- **NXP MPC-5775K**: 32-bit PowerPC e200z4 MCU, 200 MHz

## Project Structure

Each example follows standard PlatformIO project structure:
```
example-name/
├── platformio.ini    # Project configuration
├── src/              # Source files
├── include/          # Header files
├── linker.ld         # Linker script
├── linker/           # Additional linker scripts (reference)
└── README.md         # Example-specific documentation
```

## Building Examples

To build an example, navigate to the example directory within its taxonomy structure:

```bash
cd <board>/<category>/<example-name>
pio run -e <board-name>
```

For example:
```bash
cd mpc5744p/basics/hello-world
pio run -e mpc5744p
```

Or for framework examples:
```bash
cd frameworks/freertos/freertos-blink
pio run -e mpc5748g
```

## License

Apache License 2.0 - same as the platform repository

## Repository Structure

- **Platform Repository**: [platform-nxppowerpc](https://github.com/dapperfu/platform-nxppowerpc)
  - SSH: `git@github.com:dapperfu/platform-nxppowerpc.git`
  - HTTPS: `https://github.com/dapperfu/platform-nxppowerpc.git`
  - Contains platform definition, builders, board configurations
  - Pure platform code only

- **Examples Repository**: [platform-nxppowerpc-examples](https://github.com/dapperfu/platform-nxppowerpc-examples) (this repo)
  - SSH: `git@github.com/dapperfu/platform-nxppowerpc-examples.git`
  - HTTPS: `https://github.com/dapperfu/platform-nxppowerpc-examples.git`
  - Contains example projects and demonstrations
  - References the platform repository

## Contributing

Contributions welcome! Please ensure examples:
- Follow PlatformIO project conventions
- Include appropriate documentation
- Build successfully with the current platform version
- Demonstrate clear use cases for the platform
