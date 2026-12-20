import sys,struct,starts as S
d=S.d
va,vs,ro=[s for s in S.secs if s[0]<=0x401000<s[0]+s[1]][0]
tg={int(x,16) for x in sys.argv[1:]}
import re
for i in range(ro,ro+vs-5):
    b=d[i]
    if b in (0xE8,0xE9):
        t=va+(i-ro)+5+struct.unpack_from('<i',d,i+1)[0]
        if t in tg: print('%08x -> %08x %s'%(va+i-ro,t,'call' if b==0xE8 else 'jmp'))
for t in tg:
    p=struct.pack('<I',t); j=d.find(p)
    while j>=0: print('dword ref to %08x at file %x'%(t,j)); j=d.find(p,j+1)
