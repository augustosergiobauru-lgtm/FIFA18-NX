"""Original isolated instruction fixtures, no game content. PPC32 subset only."""
import os, pathlib, random, struct, subprocess, tempfile
from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_ARCH_ARM64, UC_MODE_ARM
from unicorn.ppc_const import UC_PPC_REG_3, UC_PPC_REG_4
from unicorn.arm64_const import UC_ARM64_REG_X0, UC_ARM64_REG_X1, UC_ARM64_REG_X30, UC_ARM64_REG_PC
ROOT=pathlib.Path(__file__).resolve().parents[1]
mask=0xffffffff
base=0x10000
data=0x12000
stop=0x13000
def xform(rs,ra,rb,xo):
    return (31<<26)|(rs<<21)|(ra<<16)|(rb<<11)|(xo<<1)
ops={
    'add32': (xform(3,3,4,266),lambda a,b:(a+b)&mask),
    'sub32': (xform(3,4,3,40),lambda a,b:(a-b)&mask),
    'xor32': (xform(3,3,4,316),lambda a,b:a^b),
    'and32': (xform(3,3,4,28),lambda a,b:a&b),
    'or32': (xform(3,3,4,444),lambda a,b:a|b),
    'mul32': (xform(3,3,4,235),lambda a,b:(a*b)&mask),
    'read_be32': ((32<<26)|(3<<21)|(3<<16),lambda a,b:a),
}
def ppc_eval(ins,a,b,read):
    u=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
    u.mem_map(base,0x4000);u.mem_write(base,struct.pack('>I',ins))
    u.reg_write(UC_PPC_REG_3,data if read else a);u.reg_write(UC_PPC_REG_4,b)
    if read:u.mem_write(data,struct.pack('>I',a))
    u.emu_start(base,base+4,count=1)
    return u.reg_read(UC_PPC_REG_3)&mask
def arm_eval(code,a,b,read):
    u=Uc(UC_ARCH_ARM64,UC_MODE_ARM)
    u.mem_map(base,0x4000);u.mem_write(base,code)
    u.reg_write(UC_ARM64_REG_X0,data if read else a);u.reg_write(UC_ARM64_REG_X1,b)
    u.reg_write(UC_ARM64_REG_X30,stop)
    if read:u.mem_write(data,struct.pack('>I',a))
    u.emu_start(base,stop,count=100)
    assert u.reg_read(UC_ARM64_REG_PC)==stop
    return u.reg_read(UC_ARM64_REG_X0)&mask
def main():
    rng=random.Random(18)
    edge=[0,1,0x80000000,0x7fffffff,mask,0x01020304]
    pairs=[(a,b) for a in edge for b in edge]+[(rng.getrandbits(32),rng.getrandbits(32)) for _ in range(92)]
    with tempfile.TemporaryDirectory() as tmp:
        obj=pathlib.Path(tmp)/'ops.o'
        subprocess.run(['aarch64-none-elf-gcc','-O2','-ffunction-sections','-ffreestanding','-c',str(ROOT/'source/operations.c'),'-o',str(obj)],check=True)
        count=0
        for name,(ins,ref) in ops.items():
            binary=pathlib.Path(tmp)/'code.bin'
            subprocess.run(['aarch64-none-elf-objcopy','-j','.text.'+name,'-O','binary',str(obj),str(binary)],check=True)
            code=binary.read_bytes()
            assert code
            for a,b in pairs:
                read=name=='read_be32'
                p=ppc_eval(ins,a,b,read)
                h=arm_eval(code,a,b,read)
                assert p==h==ref(a,b),(name,a,b,p,h)
                count+=1
            print(f'{name}: {len(pairs)} PASS')
        print(f'TOTAL: {count} PPC32 vs ARM64 vs reference comparisons passed')
if __name__=='__main__':main()
