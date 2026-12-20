#!/usr/bin/env python3
"""vt.py ADDR... : for each address, the .rdata dwords that hold it (VA) and the run of code pointers around it (a vftable guess)."""
import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for k in range(nsec):
    o=pe+24+opt+k*40; name=d[o:o+8].rstrip(b'\0').decode(); vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); secs.append((name,va+0x400000,vs,rp))
def f2v(off):
    for n,va,vs,rp in secs:
        if rp<=off<rp+vs: return va+off-rp,n
    return None,None
def v2f(v):
    for n,va,vs,rp in secs:
        if va<=v<va+vs: return rp+v-va
text=[s for s in secs if s[0]=='.text'][0]
iscode=lambda x: text[1]<=x<text[1]+text[2]
for a in sys.argv[1:]:
    v=int(a,16); pat=struct.pack('<I',v); i=d.find(pat)
    while i>=0:
        va,sn=f2v(i)
        if sn and sn!='.text':
            # walk back to vftable start
            s=i
            while iscode(struct.unpack_from('<I',d,s-4)[0]): s-=4
            e=i
            while iscode(struct.unpack_from('<I',d,e+4)[0]): e+=4
            sv=f2v(s)[0]; slots=[struct.unpack_from('<I',d,x)[0] for x in range(s,e+4,4)]
            print(a,'at',hex(va),sn,'run start',hex(sv),'slot',(i-s)//4,'of',len(slots),' '.join('%08x'%x for x in slots[:24]))
        i=d.find(pat,i+1)
