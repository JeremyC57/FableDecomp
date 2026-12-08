# vtdiff.py <addr>...: retail vftable of the pool row's class vs its base's vftable; per differing slot the landed leaf / bound spelling.
import sys,os,struct,glob,re
W=os.environ['W']; A=os.environ['A']
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
secs=[(E[so+40*i:so+40*i+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def rd(va,k):
    for n,vsz,va_,rs,rp in secs:
        if va_<=va-0x400000<va_+max(vsz,rs): return E[rp+va-0x400000-va_:rp+va-0x400000-va_+k]
txt=[(va_+0x400000,vsz) for n,vsz,va_,rs,rp in secs if n==b'.text'][0]
def vt(v):
    out=[]
    while True:
        x=struct.unpack('<I',rd(v+4*len(out),4))[0]
        if not (txt[0]<=x<txt[0]+txt[1]): return out
        out.append(x)
bound={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); bound.setdefault(q[0],q[1])
def nm(a):
    for d in filter(None,os.environ.get('RSX','').split(':')):   # BEH9: a respell run's rows/ (BEST AFTER) first
        f=f'{d}/rows/{a}.cpp'
        if os.path.exists(f):
            m=re.search(r'// Leaf: (\S+)',open(f).read())
            if m: return m.group(1)
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m and m.group(1).startswith('?'): return m.group(1)
    return bound.get(a,'UNLANDED')
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/isurvey.tsv')}
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
basevt=int(sys.argv[1],16) if sys.argv[1].startswith('0x') else 0x01288C60
for a in [x for x in sys.argv[1:] if not x.startswith('0x')]:
    r=sv[a]; C=r[2]; v=int(r[7],16); s=vt(v); b=vt(basevt)
    d=[(k,'%08x'%s[k]) for k in range(len(s)) if k>=len(b) or s[k]!=b[k]]
    print(f'{a} {C} vt={r[7]} n={len(s)} base_n={len(b)} diff:',' '.join(f'{k}={x}:{nm(x)}' for k,x in d if k>0))
