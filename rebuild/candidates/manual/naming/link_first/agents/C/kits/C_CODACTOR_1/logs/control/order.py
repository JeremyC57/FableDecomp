"""order.py CODAApi.lib TREE: functions of CodaContext.obj (CODAApi.lib, library order) whose name a landed row of the head has, with the row's address in Fable.exe; which stand in the library's order."""
import glob,re,struct,sys
def objs(p):
    d=open(p,'rb').read(); o=8; ln=b''
    while o+60<=len(d):
        n=d[o:o+16].decode('latin1').rstrip(); z=int(d[o+48:o+58]); b=d[o+60:o+60+z]
        if n=='//': ln=b
        elif n!='/':
            if n[0]=='/': k=int(n[1:]); n=ln[k:].split(b'\0')[0].decode('latin1')
            yield n,b
        o+=60+z+(z&1)
def funcs(b):
    m,ns,_,ps,nsym,oh,_=struct.unpack_from('<HHIIIHH',b); st=ps+18*nsym
    def nm(e): return b[e:e+8].rstrip(b'\0').decode('latin1') if b[e:e+4]!=b'\0'*4 else b[st+struct.unpack_from('<I',b,e+4)[0]:].split(b'\0')[0].decode('latin1')
    sec=[]
    for i in range(ns):
        q=20+oh+40*i; sec.append((b[q:q+8].rstrip(b'\0').decode(),struct.unpack_from('<I',b,q+16)[0],struct.unpack_from('<I',b,q+36)[0]))
    sel={}; out=[]; i=0
    while i<nsym:
        e=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,e+8); n=nm(e)
        if c==3 and a and s>0 and s not in sel: sel[s]=b[e+18+14]
        elif c in(2,3) and t==0x20 and s>0: out.append((s,v,n,c))
        i+=1+a
    return [(s,v,sec[s-1][0],sec[s-1][1],sel.get(s) if sec[s-1][2]&0x1000 else 'plain',n) for s,v,n,c in out]
lib,W=sys.argv[1:3]
F=[r for n,b in objs(lib) if n.lower().endswith('codacontext.obj') for r in sorted(funcs(b)) if r[2]=='.text']
own={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.split('\t')
    if q[0][:2]=='00': own.setdefault(q[1],set()).add(q[0])
for f in glob.glob(W+'/rebuild/src/compiled/00/c[34]/*.cpp'):
    m=re.search(r'(?m)^// Leaf:[ \t]*(\S+)',open(f,encoding='latin-1').read())
    if m: own.setdefault(m[1],set()).add(f[-12:-4])
two={'??0CCoda3DSource@@QAE@XZ':'00c3d970','??0CCodaEnvironment@@QAE@XZ':'00c3cea0'}
R=[]; multi=[]
for i,r in enumerate(F):
    n=r[5]; s={two[n]} if n in two else own.get(n,set())
    if len(s)>1: multi.append((n,s))
    if len(s)==1: R.append((i,int(min(s),16),n,r[3],r[4]))
v=[x[1] for x in R]; best=[1]*len(v); prev=[-1]*len(v)
for i in range(len(v)):
    for j in range(i):
        if v[j]<v[i] and best[j]+1>best[i]: best[i]=best[j]+1; prev[i]=j
k=max(range(len(v)),key=lambda i:best[i]); keep=set()
while k>=0: keep.add(k); k=prev[k]
for i,x in enumerate(R): print('%08X %4d sel %s %s %s'%(x[1],x[3],x[4],'      ' if i in keep else 'OTHER ',x[2]))
print('functions of the object',len(F),'with a named row',len(R),'in the library order',len(keep),'not',len(R)-len(keep),'more than one row',multi)
