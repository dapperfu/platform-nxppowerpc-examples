# Assembly File Compilation Status

## Summary
- **Total examples**: 47
- **Building successfully**: 2 (framework examples)
- **Failing due to assembly syntax**: 45

## Successful Examples
1. `frameworks/baremetal/baremetal-blink` - No assembly interrupt handlers
2. `frameworks/freertos/freertos-blink` - No assembly interrupt handlers

## Issue
All examples with `intc_sw_handlers.S` files fail to compile due to GCC 4.9.4 PowerPC VLE assembler limitations. The assembler reports "unsupported relocation" errors for:
- Register indirect addressing: `e_stwu r1,-0x50(r1)`
- PowerPC relocations: `INTC_IACKR@ha`, `INTC_EOIR@l(r3)`

## Fixes Applied
1. ✅ Fixed register indirect syntax: Removed spaces before parentheses
2. ✅ Removed `.vle` directive (Green Hills specific, not GCC)
3. ✅ Fixed linker script path spacing

## Remaining Issues
The assembly files were written for Green Hills Compiler syntax which GCC's assembler doesn't fully support. The `@ha` and `@l` relocations and certain VLE instruction forms cause assembler errors.

## Potential Solutions
1. Rewrite assembly files using GCC-compatible syntax
2. Use pre-compiled object files instead of source
3. Convert interrupt handlers to C with inline assembly
4. Update to newer GCC toolchain version (if available)
