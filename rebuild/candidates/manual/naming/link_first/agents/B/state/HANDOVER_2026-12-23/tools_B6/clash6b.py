"""clash6b.py NEWOBJ_DIR HEADOBJ_DIR WORK_DIR HAND.tsv : (env3) every definition in a kit object of a name that another row owns and whose home is strong. Two kinds stop gate step 6b although strongpre prints 0 lines:
NEWSELF = the home gets its first self line for this name with the kit (strongpre sees no gain, HEAD had the copy already); THINROW = the row's HEAD object did not define it (also strong definitions).  HEAD = old debt, listed only."""
import sys,os
src=open('LANEROOT/sr/strongpre.py').read().split('\nn=0\n')[0]
NEW_,OLD_,WK_,HAND_=sys.argv[1:5]; sys.argv=['x',os.environ['W'],NEW_,OLD_,WK_,HAND_]; exec(src)
SELF={}
for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SELF[q[0]]=NA(q[1])
KD=os.path.dirname(os.path.abspath(hand)); _U={}
def unit(a):   # the row whose file is compiled: a thin row (its only code line is the #include of a landed row's .cpp) belongs to that row's unit and is one object with it in the link
    if a not in _U:
        f=[x for x in (KD+'/thin/%s.cpp'%a,KD+'/src/%s.cpp'%a) if os.path.exists(x)] or glob.glob(T+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); r=a
        if f:
            L=[l for l in open(f[0],encoding='utf-8',errors='replace').read().replace('\r','').split('\n') if l.strip() and not l.startswith('//')]
            m=re.match(r'#include "[^"]*_([0-9a-f]{8})\.cpp"',L[0]) if len(L)==1 else None
            if m and m[1]!=a: r=unit(m[1])
        _U[a]=r
    return _U[a]
n=0
for a in A:
    F=sel(NEW+'/%s.obj'%a); G=sel(OLD+'/%s.obj'%a)
    for s,k in F.items():
        if '?A0x' in s: continue   # anonymous namespace: the name differs per file, no clash
        for h in sorted(((H.get(NA(s),set())-set(own))|{x for x,v in own.items() if NA(v)==NA(s)})-{a}):
            o=NEW+'/%s.obj'%h if h in A else home(h); r=sel(o) if os.path.exists(o) else {}; q=[r[x] for x in r if NA(x)==NA(s)]
            hk=q[0] if q else '?'
            if hk=='Any' and k=='Any': continue
            if unit(a)==unit(h): continue   # one unit, one object in the link
            new=h in own and SELF.get(h)!=NA(s)
            kind='NEWSELF' if new else 'THINROW' if s not in G else 'HEAD'
            print(kind,a,k,s[:120],'home',h,hk); n+=kind!='HEAD'
print('clash6b:',len(A),'rows',n,'STOP'); sys.exit(1 if n else 0)
