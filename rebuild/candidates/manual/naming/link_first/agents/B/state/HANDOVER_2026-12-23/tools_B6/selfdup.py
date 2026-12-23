"""selfdup.py kNN|KDIR [NEWOBJDIR]: (env3; W = a FullDecomp tree) gate step 6b for the kit's own names outside the kit: every kit self (HAND owner = target) that has no line, or another one, in self_symbols.tsv and that a landed object
outside the kit (orphan_cache census) also defines, when the home or that copy is strong. outdiff.py looks at pick-any selves only; clash6b.py at the kit's own objects only. exit 1 when one is found."""
import sys,os,glob
P='LANEROOT/p9_b6/'; k=sys.argv[1]; T=os.environ['W']; KD=(k if '/' in k else P+k).rstrip('/'); NEW=os.path.abspath(sys.argv[2]) if len(sys.argv)>2 else KD+'/l/n'
src=open('LANEROOT/sr/strongpre.py').read().split('\nn=0\n')[0]; wk=KD+'/sd'; os.makedirs(wk,exist_ok=True)
HANDF=KD+'/HAND.tsv'; sys.argv=['x',T,NEW,NEW,wk,HANDF]; exec(src)
SELF=dict(l.split('\t')[:2] for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace') if '\t' in l)
R=[l.split('\t') for l in open(HANDF).read().split('\n')[1:] if l]; own_={r[0] for r in R}|{os.path.basename(f)[:8] for f in glob.glob(KD+'/thin/*.cpp')}
N={}
for r in R:
    if r[0]==r[3].strip()[:8] and '?A0x' not in r[2] and (SELF.get(r[0]) or '').strip()!=r[2]: N.setdefault(r[2],set()).add(r[0])
new={}
for e in os.scandir('LANEROOT/orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in new or m>new[a][0]: new[a]=(m,e.path)
def unit(a,c={}):   # a thin row belongs to the row whose .cpp it includes
    if a in c: return c[a]
    f=[x for x in [KD+'/thin/%s.cpp'%a] if os.path.exists(x)] or glob.glob(T+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); r=a
    if f:
        L=[l for l in open(f[0],encoding='utf-8',errors='replace').read().replace('\r','').split('\n') if l.strip() and not l.startswith('//')]
        m=re.match(r'#include "[^"]*_([0-9a-f]{8})\.cpp"',L[0]) if len(L)==1 else None
        if m and m[1]!=a: r=unit(m[1])
    c[a]=r; return r
n=0
for a,(m,p) in sorted(new.items()):
    if a in own_: continue
    for l in open(p,encoding='utf-8',errors='replace'):
        kk,_,s=l.rstrip('\n').partition('\t')
        if kk=='U' or s not in N: continue
        o=home(a); d=sel(o) if os.path.exists(o) else {}
        if s not in d: continue
        for h in sorted(N[s]):
            if unit(a)==unit(h): continue
            q=NEW+'/%s.obj'%h; hk=(sel(q) if os.path.exists(q) else {}).get(s,'?')
            if hk=='Any' and d[s]=='Any': continue
            n+=1; print('SELFDUP',h,hk,'also defined in',a,d[s],s[:140])
print('selfdup:',k,len(N),'new selves,',n,'STOP'); sys.exit(1 if n else 0)
