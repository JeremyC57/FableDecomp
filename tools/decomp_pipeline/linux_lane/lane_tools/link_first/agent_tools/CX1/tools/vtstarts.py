#!/usr/bin/env python3
"""vtstarts.py LO HI : every dword VA in [LO,HI) (step 4) that code references as an imm32 (vftable starts: ctor/dtor stores), with the referencing
function guess (the code site) and the slots up to the next referenced start."""
import os,sys,struct,bisect
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for k in range(nsec):
    o=pe+24+opt+k*40; name=d[o:o+8].rstrip(b'\0').decode(); vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((name,va+0x400000,vs,rp))
t=[s for s in secs if s[0]=='.text'][0]; tb=d[t[3]:t[3]+t[2]]
def v2f(v):
    for n,va,vs,rp in secs:
        if va<=v<va+vs: return rp+v-va
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
refs={}
for v in range(lo,hi,4):
    pat=struct.pack('<I',v); i=tb.find(pat)
    while i>=0:
        refs.setdefault(v,[]).append(t[1]+i); i=tb.find(pat,i+1)
starts=sorted(refs)
for k,v in enumerate(starts):
    e=starts[k+1] if k+1<len(starts) else hi
    sl=[struct.unpack_from('<I',d,v2f(x))[0] for x in range(v,e,4)]
    print('%08x'%v, 'refs', ' '.join('%08x'%r for r in refs[v][:6]), '| slots', len(sl), ' '.join('%08x'%x for x in sl[:40]))
