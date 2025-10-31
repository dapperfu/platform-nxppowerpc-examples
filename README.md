# NXP PowerPC VLE PlatformIO Examples

This repository contains example projects for the NXP PowerPC VLE PlatformIO platform.

## Prerequisites

- PlatformIO Core or PlatformIO IDE
- NXP PowerPC VLE PlatformIO platform installed (see platform repository)
- PowerPC EABI VLE toolchain (automatically installed or provided locally)

## Installation

1. Install the platform from the main repository:
   ```bash
   pio platform install https://github.com/dapperfu/platform-nxppowerpc.git
   ```
   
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

## Examples

### FreeRTOS Blink

A simple LED blink example using FreeRTOS tasks.

**Location:** `freertos-blink/`

**Building:**
```bash
cd freertos-blink
pio run -e mpc5748g
# or
pio run -e mpc5748p
```

**Note:** This example requires FreeRTOS to be placed in `lib/FreeRTOS/`. The framework will automatically detect and use it.

### Baremetal Blink

A minimal baremetal LED blink example (if available).

**Location:** `baremetal-blink/`

**Building:**
```bash
cd baremetal-blink
pio run -e mpc5748g
```

## Supported Boards

- **NXP MPC-5748G**: 32-bit PowerPC e200z4 MCU, 120 MHz
- **NXP MPC-5748P**: 32-bit PowerPC e200z4 MCU, 120 MHz

## Project Structure

Each example follows standard PlatformIO project structure:
```
example-name/
├── platformio.ini    # Project configuration
├── src/              # Source files
├── include/          # Header files
├── lib/              # Library dependencies (e.g., FreeRTOS)
└── README.md         # Example-specific documentation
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
  - SSH: `git@github.com:dapperfu/platform-nxppowerpc-examples.git`
  - HTTPS: `https://github.com/dapperfu/platform-nxppowerpc-examples.git`
  - Contains example projects and demonstrations
  - References the platform repository

## Contributing

Contributions welcome! Please ensure examples:
- Follow PlatformIO project conventions
- Include appropriate documentation
- Build successfully with the current platform version
- Demonstrate clear use cases for the platform

