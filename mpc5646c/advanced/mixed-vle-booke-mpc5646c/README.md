# Mixed_VLE_BookE_MPC5646C

This multicore project for MPC5646C combines MMU configuration and linker script to segregate VLE and BookE code.

## Building

```bash
cd mixed-vle-booke-mpc5646c
pio run -e mpc5646c
```

## Project Structure

- `src/` - Source files
- `include/` - Header files
- `linker.ld` - Linker script
- `platformio.ini` - PlatformIO configuration
