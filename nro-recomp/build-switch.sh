#!/usr/bin/env bash
set -euxo pipefail
cd /work
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"
sdk=/work/sdk
gen=/work/generated
out=/work/dist
mkdir -p "$out" /work/objects
# GCC 15 ignores attributes before extern "C" in the upstream test macro.
# Override the declaration only, not the generated PPC implementation.
# No rexguest runtime registration is needed by this standalone probe.
cat > /work/objects/nx_codegen_abi.h <<'EOF'
#pragma once
#define DEFINE_REX_FUNC(name) \
  extern "C" REX_FUNC(__imp__##name); \
  extern "C" __attribute__((weak, alias("__imp__" #name))) REX_FUNC(name); \
  extern "C" REX_FUNC(__imp__##name)
EOF
arch=(-march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft)
flags=(-std=gnu++23 -O2 -fPIE -ffunction-sections -fdata-sections -D__SWITCH__ -DREX_PHYSICAL_OFFSET_IN_CODE=0 -DNDEBUG "${arch[@]}" -I"$DEVKITPRO/libnx/include" -I"$sdk/include" -I"$sdk/thirdparty/simde" -I"$sdk/thirdparty/tracy/public" -I"$sdk/out/build/linux-amd64/include" -I"$gen" -isystem "$sdk/switch_compat")
objs=()
for cpp in "$gen"/ppc_test_functions.cpp /work/project/nro-recomp/main.cpp; do
  obj="/work/objects/$(basename "$cpp").o"
  aarch64-none-elf-g++ "${flags[@]}" -include /work/objects/nx_codegen_abi.h -c "$cpp" -o "$obj"
  objs+=("$obj")
done
# The libnx switch_rules use -fPIE for BOTH compilation and linkage.
# No C++ standard-library runtime should be necessary for this arithmetic probe.
# Prefer the C driver to avoid importing unnecessary libstdc++ objects.
link=(-specs="$DEVKITPRO/libnx/switch.specs" "${arch[@]}" -fPIE -Wl,--gc-sections,-Map,/work/objects/probe.map "${objs[@]}" -L"$DEVKITPRO/libnx/lib" -lnx -lm -o /work/objects/probe.elf)
if ! aarch64-none-elf-gcc "${link[@]}"; then
  # If the host C++ compiler emits runtime references, retry with the C++ driver.
  aarch64-none-elf-readelf -Wr "${objs[@]}"
  aarch64-none-elf-g++ "${link[@]}" || { tail -150 /work/objects/probe.map; exit 1; }
fi
aarch64-none-elf-readelf -h /work/objects/probe.elf | tee "$out/ELF-header.txt"
grep -q AArch64 "$out/ELF-header.txt"
aarch64-none-elf-nm /work/objects/probe.elf > "$out/symbols.txt"
grep -q ' nx_probe_82010000
nacptool --create "ReXGlue PPC Probe" "FIFA18-NX Lab" 0.2.0 /work/objects/probe.nacp
elf2nro /work/objects/probe.elf "$out/ReXGlueNX-PPC-Probe.nro" --nacp=/work/objects/probe.nacp
test "$(od -An -j16 -N4 -tc "$out/ReXGlueNX-PPC-Probe.nro" | tr -d ' \n')" = NRO0
cp /work/project/nro-recomp/nx_probe.s /work/objects/nx_codegen_abi.h "$out/"
cp "$gen"/ppc_test_functions.cpp "$gen"/ppc_config.h "$gen"/ppc_test_decls.h "$out/"
cp "$sdk/LICENSE" "$out/LICENSE-ReXGlue.txt"
cp "$sdk/thirdparty/simde/COPYING" "$out/LICENSE-SIMDe.txt"
cp /work/LICENSE-libnx.txt "$out/"
cp /work/project/nro-recomp/README.md "$out/"
(cd "$out" && sha256sum ./*.nro ./*.s ./*.cpp > SHA256SUMS.txt)
 "$out/symbols.txt"
grep -q ' __imp__nx_probe_82010000
nacptool --create "ReXGlue PPC Probe" "FIFA18-NX Lab" 0.2.0 /work/objects/probe.nacp
elf2nro /work/objects/probe.elf "$out/ReXGlueNX-PPC-Probe.nro" --nacp=/work/objects/probe.nacp
test "$(od -An -j16 -N4 -tc "$out/ReXGlueNX-PPC-Probe.nro" | tr -d ' \n')" = NRO0
cp /work/project/nro-recomp/nx_probe.s "$out/"
cp "$gen"/ppc_test_functions.cpp "$gen"/ppc_config.h "$gen"/ppc_test_decls.h "$out/"
cp "$sdk/LICENSE" "$out/LICENSE-ReXGlue.txt"
cp "$sdk/thirdparty/simde/COPYING" "$out/LICENSE-SIMDe.txt"
cp /work/LICENSE-libnx.txt "$out/"
cp /work/project/nro-recomp/README.md "$out/"
(cd "$out" && sha256sum ./*.nro ./*.s ./*.cpp > SHA256SUMS.txt)
 "$out/symbols.txt"
nacptool --create "ReXGlue PPC Probe" "FIFA18-NX Lab" 0.2.0 /work/objects/probe.nacp
elf2nro /work/objects/probe.elf "$out/ReXGlueNX-PPC-Probe.nro" --nacp=/work/objects/probe.nacp
test "$(od -An -j16 -N4 -tc "$out/ReXGlueNX-PPC-Probe.nro" | tr -d ' \n')" = NRO0
cp /work/project/nro-recomp/nx_probe.s "$out/"
cp "$gen"/ppc_test_functions.cpp "$gen"/ppc_config.h "$gen"/ppc_test_decls.h "$out/"
cp "$sdk/LICENSE" "$out/LICENSE-ReXGlue.txt"
cp "$sdk/thirdparty/simde/COPYING" "$out/LICENSE-SIMDe.txt"
cp /work/LICENSE-libnx.txt "$out/"
cp /work/project/nro-recomp/README.md "$out/"
(cd "$out" && sha256sum ./*.nro ./*.s ./*.cpp > SHA256SUMS.txt)
