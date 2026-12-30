"""samecode.py ADDR=OBJ:SYMBOL ..: every place in the code of Fable.exe with the code of a function: references (calls, addresses) masked, at EVERY byte, no filler asked for.
A place counts as a function if the catalog has a start there; the length comes from the object. calls=N: print the groups by the target of the N-th reference"""
import sys,os,re,struct,bisect
L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5'); import fn
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; k=struct.unpack_from('<H',X,pe+6)[0]; o=pe+24+struct.unpack_from('<H',X,pe+20)[0]; SE=[(X[o+40*i:o+40*i+8].rstrip(b'\0').decode('latin1'),)+struct.unpack_from('<IIII',X,o+40*i+8)+struct.unpack_from('<I',X,o+40*i+36) for i in range(k)]
ST={}   # starts: manifest, partition, landed rows
for l in open(L+'tree/rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t')[0].lower().replace('0x','')
    if re.fullmatch('[0-9a-f]{8}',q): ST[int(q,16)]='manifest'
D=L+'tree/rebuild/manifest/function_partition/'
for f in os.listdir(D):
    for l in open(D+f,errors='replace'):
        q=l.split('\t')[0].lower().replace('0x','')
        if re.fullmatch('[0-9a-f]{8}',q): ST.setdefault(int(q,16),'partition')
def places(obj,sym):
    d,R=fn.fn(obj,sym); m=set()
    for r in R: m.update(range(r[0],r[0]+4))
    p=b''.join(b'.' if i in m else re.escape(d[i:i+1]) for i in range(len(d))); P=[]; rx=re.compile(p,re.S)
    for n,vs,va,rs,rp,fl in SE:
        if not fl&0x20000020: continue
        b=X[rp:rp+min(rs,vs) if vs else rp+rs]; i=0
        while 1:
            x=rx.search(b,i)
            if not x: break
            P.append(0x400000+va+x.start()); i=x.start()+1
    return d,R,P
def tgt(a,R,j):
    of,_,ty=sorted(R)[j]; v=struct.unpack('<i',fn.rd(a+of,4))[0]; return (a+of+4+v)&0xffffffff if ty==20 else v&0xffffffff
if __name__=='__main__':
    g=None
    for w in sys.argv[1:]:
        if w.startswith('calls='): g=int(w[6:]); continue
        a,q=w.split('=',1); obj,sym=q.split(':',1); a=int(a,16); d,R,P=places(obj,sym); F=[p for p in P if p in ST]; N=[p for p in P if p not in ST]
        print('%08x %3d bytes: %d places, %d of them starts of the catalog'%(a,len(d),len(P),len(F)),'(itself %s)'%('found' if a in P else 'NOT FOUND'),' '.join('%08x'%p for p in P[:8]),'| not a start:',' '.join('%08x'%p for p in N[:8]) or '-')
        if g is not None:
            G={}
            for p in P: G.setdefault(tgt(p,R,g),[]).append(p)
            z={}
            for t in G: z[len(G[t])]=z.get(len(G[t]),0)+1
            print('   groups by reference %d: %d; size -> number'%(g,len(G)),z,'| own group','%08x'%tgt(a,R,g),['%08x'%p for p in G[tgt(a,R,g)]])
            for t_ in G:
                if len(G[t_])>2 or w.endswith('+all'): print('     ','%08x'%t_,' '.join('%08x'%p for p in G[t_][:12]))
