import sys,struct
import os
d=open(os.environ["FABLE_EXE"],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]
ns=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+so+40*i
    vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8)
    secs.append((0x400000+va,vs,ro))
def off(v):
    for va,vs,ro in secs:
        if va<=v<va+vs: return ro+v-va
def starts(lo,hi):
    r=[]
    for v in range(lo&~15,hi,16):
        o=off(v)
        if d[o-1]==0xCC and d[o]!=0xCC: r.append(v)
    return r
if __name__=='__main__':
    lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
    print(' '.join('%08x'%v for v in starts(lo,hi)))
