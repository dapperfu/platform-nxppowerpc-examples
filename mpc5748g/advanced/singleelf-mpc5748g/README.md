# SingleElf_MPC5748G

This project combines initialization and support for all cores built into a single ELF executable.

## Building

```bash
cd singleelf-mpc5748g
pio run -e mpc5748g
```

## Project Structure

- `src/` - Source files
- `include/` - Header files
- `linker.ld` - Linker script
- `platformio.ini` - PlatformIO configuration
