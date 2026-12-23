"""Basic static validation. Does not emulate or certify console execution."""
import pathlib
import struct
import sys

p = pathlib.Path(sys.argv[1])
data = p.read_bytes()
if len(data) < 0x80 or data[0x10:0x14] != b"NRO0":
    raise SystemExit("FAIL: missing NRO0 header")
size = struct.unpack_from("<I", data, 0x18)[0]
if not 0x80 <= size <= len(data):
    raise SystemExit("FAIL: invalid image size")
for name, pos in (("text", 0x20), ("rodata", 0x28), ("data", 0x30)):
    offset, length = struct.unpack_from("<II", data, pos)
    if offset > size or length > size - offset:
        raise SystemExit(f"FAIL: out-of-bounds {name} segment")
    print(f"{name}: offset={offset:#x}, size={length:#x}")
print(f"PASS NRO structure: {p.name}, {len(data)} bytes")
