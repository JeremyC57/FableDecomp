# zc.py ROW...: compile HEAD's row with and without /Zc:wchar_t; own function bytes equal? which names change, and are the new ones in a PDB
from lib import *
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
def load(p):
    r=coff(p); return r
def fn(p,leaf):
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; po,ns=struct.unpack_from('<II',d,8); st=po+18*ns; out={}; i=0; und=set()
    secs=[]
    for k in range(n):
        o=20+40*k; sz,off,ro,_,nr=struct.unpack_from('<IIIIH',d,o+16); secs.append((d[o:o+8],sz,off,ro,nr))
    syms={}
    while i<ns:
        o=po+18*i; nm=d[o:o+8]
        s=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
        v,sc,ty,cl,aux=struct.unpack_from('<IhHBB',d,o+8); syms[i]=(s,v,sc,cl); i+=1+aux
    return d,secs,syms
def body(p,want=None,skip=None):
    d,secs,syms=fn(p,None); res={}
    for i,(s,v,sc,cl) in syms.items():
        if cl==2 and sc>0 and secs[sc-1][0].startswith(b'.text'):
            _,sz,off,ro,nr=secs[sc-1]; res[s]=(bytes(d[off:off+sz]),v)
    return res,{s for s,v,sc,cl in syms.values() if cl==2}
ok=bad=0; new=collections.Counter(); T={}
for l in open(L+'/k/PBW.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>2: T[q[1]]=q[2]
for a in sys.argv[1:]:
    f=flags(a); p0=L+'/zc/%s.0.obj'%a; p1=L+'/zc/%s.1.obj'%a
    for p,x in((p0,''),(p1,' /Zc:wchar_t')):
        if os.path.exists(p): os.unlink(p)
        r,e=cc(src(a),p,f+x)
    if not os.path.exists(p1): bad+=1; print(a,'COMPILE',e.strip().split('\n')[-1][:200] if e else ''); continue
    b0,s0=body(p0); b1,s1=body(p1)
    same=sorted(v[0] for v in b0.values())==sorted(v[0] for v in b1.values())
    ch=[(x) for x in sorted(s1-s0)]
    for x in ch: new[(x,'PDB' if pdb(x) else 'known' if x in T.values() else 'NOT-IN-PDB')]+=1
    ok+=same; bad+=not same
    if not same: print(a,'BYTES DIFFER')
print('same',ok,'bad',bad)
for (x,k),n in new.most_common(): print(n,k,x[:150])
