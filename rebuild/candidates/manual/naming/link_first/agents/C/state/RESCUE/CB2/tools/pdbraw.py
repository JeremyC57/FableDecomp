"""pdbraw.py NAME.. | -f FILE : which of the three PDBs have a decorated name, read from the public symbol records (S_PUB32 0x110E) of the raw files, not from ghidra_out's lists, which leave some publics out
(main, 2026-12-27: 17 ??_G names and Behaviours were said to be missing). sets(name) -> ['Ego_r.pdb',..] in the order Ego_r, FableWin, Ego_d; pub(pdb) -> {name: number of records}. The index is cached beside the kits."""
import struct,mmap,os,sys,pickle
B='/tmp/claude-0/s/912842151751/scratchpad/pdb/debug tlc/'; C='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tmp/pdbraw_%s.pkl'; N=('Ego_r.pdb','FableWin.pdb','Ego_d.pdb'); _P={}
def _read(p):
    f=open(p,'rb'); m=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ); assert m[:24]==b'Microsoft C/C++ MSF 7.00',m[:40]
    ps,_,np,ds,_,bm=struct.unpack_from('<6I',m,32); pg=lambda i:m[i*ps:i*ps+ps]; n=(ds+ps-1)//ps
    dp=struct.unpack_from('<%dI'%n,b''.join(pg(bm+i) for i in range((n*4+ps-1)//ps)))
    d=b''.join(map(pg,dp))[:ds]; k=struct.unpack_from('<I',d,0)[0]; sz=struct.unpack_from('<%dI'%k,d,4); o=4+4*k; ST=[]
    for s in sz:
        q=0 if s==0xffffffff else (s+ps-1)//ps; ST.append((struct.unpack_from('<%dI'%q,d,o),0 if s==0xffffffff else s)); o+=4*q
    st=lambda i:b''.join(map(pg,ST[i][0]))[:ST[i][1]]
    dbi=st(3); assert struct.unpack_from('<i',dbi,0)[0]==-1; sym=st(struct.unpack_from('<H',dbi,20)[0]); D={}; T={}; o=0
    while o+4<=len(sym):
        l,t=struct.unpack_from('<HH',sym,o); T[t]=T.get(t,0)+1
        if t==0x110E: x=sym[o+14:o+2+l].split(b'\0',1)[0].decode('latin-1'); D[x]=D.get(x,0)+1
        o+=2+l
    assert o==len(sym),'symbol records broke off'; return D,T
def pub(n):
    if n not in _P:
        c=C%n[:-4]
        if not os.path.exists(c): pickle.dump(_read(B+n),open(c,'wb'))
        _P[n]=pickle.load(open(c,'rb'))[0]
    return _P[n]
def sets(x): return [n for n in N if x in pub(n)]
if __name__=='__main__':
    a=sys.argv[1:]; a=[l.split()[0] for l in open(a[1]) if l.strip()] if a[:1]==['-f'] else a
    if not a:
        for n in N: pub(n); print(n,{hex(t):c for t,c in pickle.load(open(C%n[:-4],'rb'))[1].items()},len(pub(n)))
    for x in a: print(x,' '.join(sets(x)) or 'NONE',sep='\t')
