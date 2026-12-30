"""enumr.py NAME..: the enumerators around NAME in the field lists of the three PDB files"""
import sys,struct,mmap,glob
def lst(d,p):
    # p = place of the name; walk back to the first 0x1502 record of this list by trying offsets, then forward
    q=p-6; 
    def rec(o):
        if d[o:o+2]!=b'\x02\x15': return None
        v=struct.unpack_from('<H',d,o+4)[0]; k=o+6
        if v>=0x8000: v,k={0x8000:lambda:(d[k],k+1),0x8001:lambda:(struct.unpack_from('<h',d,k)[0],k+2),0x8002:lambda:(struct.unpack_from('<H',d,k)[0],k+2),0x8003:lambda:(struct.unpack_from('<i',d,k)[0],k+4),0x8004:lambda:(struct.unpack_from('<I',d,k)[0],k+4)}.get(v,lambda:(None,k))()
        e=d.find(b'\0',k,k+200); 
        if e<0 or v is None: return None
        n=d[k:e]; e+=1
        while e%4!=st or d[e]>=0xf0:
            if d[e]>=0xf0: e+=d[e]&15 or 1
            else: break
        return n.decode('latin-1'),v,e
    st=0
    # start of the record that holds the name
    s=next((o for o in range(p-12,p-5) if d[o:o+2]==b'\x02\x15' and rec(o) and rec(o)[0].startswith(NM)),None)
    if s is None: return []
    out=[rec(s)]; o=s
    while 1:
        b=next((x for x in range(o-10,max(o-90,0),-1) if d[x:x+2]==b'\x02\x15' and rec(x) and rec(x)[2]==o),None)
        if b is None: break
        out.insert(0,rec(b)); o=b
    e=out[-1][2]
    while 1:
        r=rec(e)
        if not r: break
        out.append(r); e=r[2]
    return [(n,v) for n,v,_ in out]
for NM in sys.argv[1:]:
    for f in sorted(glob.glob('SCRATCH/pdb/debug tlc/*.pdb')):
        with open(f,'rb') as h: d=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
        i=-1; done=set()
        while 1:
            i=d.find(NM.encode()+b'\0',i+1)
            if i<0: break
            l=lst(d,i)
            if l and tuple(l) not in done and len(l)>1: done.add(tuple(l)); print(f[-13:],NM,' '.join('%s=%d'%x for x in l)[:3000])
        if done: break
