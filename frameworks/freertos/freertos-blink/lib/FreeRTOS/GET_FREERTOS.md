# Getting FreeRTOS

This directory should contain FreeRTOS Kernel source code.

## Option 1: Clone FreeRTOS Kernel Repository

```bash
cd freertos-blink/lib
rm -rf FreeRTOS  # if exists
git clone --depth 1 --branch V10.6.1 https://github.com/FreeRTOS/FreeRTOS-Kernel.git FreeRTOS
```

## Option 2: Download Release

Download from: https://github.com/FreeRTOS/FreeRTOS/releases/tag/V10.6.1

Extract and place the `FreeRTOS-Kernel` directory here as `FreeRTOS`.

## Port Files

The PowerPC VLE port files (`port.c` and `portmacro.h`) are provided in:
`FreeRTOS/portable/GCC/PowerPC/`

These are minimal implementations and may need to be customized for your specific hardware.
