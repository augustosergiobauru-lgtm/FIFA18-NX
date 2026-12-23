import random, sys
from unicorn import Uc, UC_ARCH_ARM64, UC_MODE_ARM
from unicorn.arm64_const import UC_ARM64_REG_X0, UC_ARM64_REG_SP, UC_ARM64_REG_LR, UC_ARM64_REG_PC
data = open(sys.argv[1], "rb").read()
base, stop = 0x100000, 0x1f0000
u = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
u.mem_map(base, 0x100000)
u.mem_write(base, data)
u.mem_map(0x300000, 0x100000)
r = random.Random(1814)
seeds = [0, 1, 0xffffffff, 0xffffffffffffffff, 0x123456789abcdef0] + [r.getrandbits(64) for _ in range(251)]
for seed in seeds:
    u.reg_write(UC_ARM64_REG_SP, 0x3ff000)
    u.reg_write(UC_ARM64_REG_LR, stop)
    u.reg_write(UC_ARM64_REG_X0, seed)
    u.emu_start(base, stop, count=100000)
    if u.reg_read(UC_ARM64_REG_PC) != stop:
        raise SystemExit(f"FAIL execution did not return: {seed:#x}")
    mask = u.reg_read(UC_ARM64_REG_X0)
    if mask:
        raise SystemExit(f"FAIL seed={seed:#x} mask={mask:#x}")
print(f"PASS: {len(seeds)} entradas x 11 verificacoes = {len(seeds)*11}")
