# access.py KIT|FILE.. [OBJDIR ..]: names (kit SELF_SYMBOLS, RENAME, and symbols defined or called in the objects of OBJDIR) that no PDB has, while a PDB has the same name with another access / static / virtual letter. Prints STOP ACCESS lines; exit 1 if any.
import os,re,sys,struct
S=os.environ['S']; P=set()
H=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)   # an unnamed namespace's hash is each build's and each object's own: compare without it
for f in ('Ego_r','FableWin'): P|=set(H(l.strip()) for l in open(f'{S}/research/pdbnames/{f}.txt'))
def forms(n):
    for m in re.finditer('@@(?=[A-Z][A-Z])',n):
        i=m.end(); yield n[:i]+'\0'+n[i+1:]
M={}
for p in P:
    if '@@' in p:
        for k in forms(p): M.setdefault(k,p)
def defs(o):
    d=open(o,'rb').read()
    if len(d)<20: return
    m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns; i=0
    while i<ns:
        r=d[ps+18*i:ps+18*i+18]; v,s,t,c,a=struct.unpack('<IhHBB',r[8:])
        if c==2 and (s>0 or v==0):
            x=r[:8]
            yield (d[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')).decode('latin1')
        i+=1+a
N={}
for a in sys.argv[1:]:
    if os.path.isdir(a):
        for d,_,fs in os.walk(a):
            for f in fs:
                if f.endswith('.obj'):
                    for n in defs(os.path.join(d,f)): N.setdefault(n,set()).add(f)
    else:
        for f in ('SELF_SYMBOLS.tsv','RENAME.tsv'):
            p=f'{S}/codex_review/kits/{a}/{f}'
            if os.path.exists(p):
                for l in open(p):
                    q=l.rstrip('\n').split('\t')
                    for n in q[1:]:
                        if n.startswith('?'): N.setdefault(n,set()).add(q[0])
bad=0
for n,w in sorted(N.items()):
    n=H(n)
    if n in P or '@@' not in n: continue
    h=next((M[k] for k in forms(n) if k in M),None)
    if h: bad+=1; print('STOP ACCESS',n,'PDB:',h,'|',' '.join(sorted(w)[:6]))
print('ACCESS names',len(N),'wrong',bad); sys.exit(1 if bad else 0)
