"""tabrows.py LST TABLE...: every place in Fable.exe's code that holds a table's address, the landed row it lies in, and whether that row is in LST (a kit's rows)"""
import os,re,struct,sys,bisect
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
vs,va,rs,ro=struct.unpack_from('<IIII',b,o+8); tx=b[ro:ro+rs]; base=va+0x400000
mine=set(open(sys.argv[1]).read().split()); R=sorted(int(x,16) for x in re.findall(r"Address = '([0-9a-f]{8})'",open(os.environ['S']+'/wt_coord/rebuild/build_candidates.ps1',encoding='latin-1').read())); out={}
for t in sys.argv[2:]:
    p=struct.pack('<I',int(t,16)); i=tx.find(p)
    while i>=0:
        a=base+i; r=R[bisect.bisect_right(R,a)-1]; h='%08x'%r
        out.setdefault(h,[]).append('%s@%08X%s'%(t,a,'' if a-r<0x800 else ' FAR')); i=tx.find(p,i+1)
for h in sorted(out):
    if h not in mine: print(h,*out[h])
print('in the kit:',*sorted(h for h in out if h in mine))
