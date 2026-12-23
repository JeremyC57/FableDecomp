import sys,struct
sys.path.insert(0,sys.argv[1]+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
lo,hi=0x401000,0xC00000
b=bytes(pk_all.rd(lo,hi-lo))
tg=[int(a,16) for a in sys.argv[2:]]
for i in range(len(b)-5):
    if b[i] in (0xE8,0xE9):
        t=lo+i+5+struct.unpack_from('<i',b,i+1)[0]
        if t in tg: print(hex(t),hex(lo+i),'call' if b[i]==0xE8 else 'jmp')
