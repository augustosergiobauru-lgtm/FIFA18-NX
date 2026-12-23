#!/usr/bin/env bash
set -euo pipefail
: "${DEVKITPRO:?define DEVKITPRO}"
: "${REX_INCLUDE:?path containing rex/}"
: "${SIMDE_INCLUDE:?path containing simde/}"
export PATH="$DEVKITPRO/devkitA64/bin:$DEVKITPRO/tools/bin:$PATH"
cd "$(dirname "$0")"
mkdir -p build
arch=(-march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE)
args=(-std=c++23 -O2 "${arch[@]}" -D__SWITCH__ -fno-exceptions -fno-rtti)
aarch64-none-elf-g++ "${args[@]}" -I"$REX_INCLUDE" -I"$SIMDE_INCLUDE" -c checks.cpp -o build/checks.o
aarch64-none-elf-g++ "${args[@]}" -I"$DEVKITPRO/libnx/include" -c gpu.cpp -o build/gpu.o
aarch64-none-elf-g++ -specs="$DEVKITPRO/libnx/switch.specs" "${arch[@]}" build/gpu.o build/checks.o -L"$DEVKITPRO/libnx/lib" -ldeko3d -lnx -o build/ReXGlueNX-Test.elf
nacptool --create 'ReXGlue NX Test' 'FIFA18-NX Lab' 0.1.0 build/ReXGlueNX-Test.nacp
elf2nro build/ReXGlueNX-Test.elf build/ReXGlueNX-Test.nro --nacp=build/ReXGlueNX-Test.nacp
aarch64-none-elf-g++ -std=c++23 -O2 -ffunction-sections -fno-stack-protector -fno-exceptions -fno-rtti -D__SWITCH__ -march=armv8-a+crc+crypto -I"$REX_INCLUDE" -I"$SIMDE_INCLUDE" -c checks.cpp -o build/emulated.o
aarch64-none-elf-gcc -nostartfiles -nostdlib -Wl,-Ttext=0x100000,-e,sdk_checks build/emulated.o -lc -lgcc -o build/emulated.elf
aarch64-none-elf-objcopy -O binary build/emulated.elf build/emulated.bin
python3 run_arm.py build/emulated.bin
