"""xr.py STRING : where Fable.exe pushes the string and which addresses of .data stand near; or a hex address: who refers to it"""
import sys,struct,re
b=open('SCRATCH/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',b,o+40*i) for i in range(n)]
def va(f):
    for s,vs,v,rs,r in sec:
        if r<=f<r+rs: return 0x400000+v+f-r
def off(a):
    for s,vs,v,rs,r in sec:
        if v<=a-0x400000<v+rs: return a-0x400000-v+r
for q in sys.argv[1:]:
    if re.fullmatch('0x[0-9a-f]+',q): t=[int(q,16)]
    else: t=[va(m.start()+1) for m in re.finditer(b'\0'+re.escape(q.encode())+b'\0',b)]
    for a in t:
        for m in re.finditer(re.escape(struct.pack('<I',a)),b):
            w=b[m.start()-24:m.start()+28]; print(q,hex(a),'at',hex(va(m.start()) or 0),w.hex())
