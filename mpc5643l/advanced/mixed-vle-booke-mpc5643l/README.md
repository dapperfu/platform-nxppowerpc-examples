# Mixed_VLE_BookE_MPC5643L

This project for MPC5643L combines MMU configuration and linker script to segregate VLE and BookE code.

## Building

```bash
cd mixed-vle-booke-mpc5643l
pio run -e mpc5643l
```

## Project Structure

- `src/` - Source files
- `include/` - Header files
- `linker.ld` - Linker script
- `platformio.ini` - PlatformIO configuration
