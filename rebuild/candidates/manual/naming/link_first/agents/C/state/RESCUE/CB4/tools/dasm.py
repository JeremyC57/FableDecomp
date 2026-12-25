import sys,glob
try: import capstone
except ImportError: capstone=None
d=open(glob.glob('/tmp/claude-0/s/912842151751/scratchpad/dl/game/*/Fable.exe')[0],'rb').read()
a=int(sys.argv[1],16); n=int(sys.argv[2]); b=d[a-0x400000:a-0x400000+n]
if capstone:
    for i in capstone.Cs(3,4).disasm(b,a): print(hex(i.address),i.mnemonic,i.op_str)
else: print(b.hex())
