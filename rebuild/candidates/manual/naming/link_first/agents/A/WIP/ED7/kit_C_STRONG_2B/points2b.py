"""points2b.py : the lists of the 2B tests. Every number is exact in 32 bits; the C++ test makes the same lists with the same generator."""
def lcg(s):
    while 1: s=(s*1103515245+12345)&0xffffffff; yield s>>16&0x7fff
def killer(n,thr=16):
    """median-of-three killer: ranks (small = first) that make STLport's introsort reach its depth limit (adversary: a value is fixed only when it must be)"""
    val=[None]*n; cnt=[0]; cand=[0]; INF=1<<30
    def fix(i): val[i]=cnt[0]; cnt[0]+=1
    def comp(a,b):                       # a before b ?
        if val[a] is None and val[b] is None: fix(a if a==cand[0] else b)
        if val[a] is None: cand[0]=a
        elif val[b] is None: cand[0]=b
        return (INF if val[a] is None else val[a])<(INF if val[b] is None else val[b])
    L=list(range(n)); deep=[0]
    def med(a,b,c):
        if comp(a,b): return b if comp(b,c) else c if comp(a,c) else a
        return a if comp(a,c) else c if comp(b,c) else b
    def part(f,l,p):
        while 1:
            while comp(L[f],p): f+=1
            l-=1
            while comp(p,L[l]): l-=1
            if not f<l: return f
            L[f],L[l]=L[l],L[f]; f+=1
    def loop(f,l,d):
        while l-f>thr:
            if d==0: deep[0]=max(deep[0],l-f); return
            d-=1; c=part(f,l,med(L[f],L[f+(l-f)//2],L[l-1])); loop(c,l,d); l=c
    k=0; m=n
    while m!=1: m>>=1; k+=1
    loop(0,n,2*k)
    for i in range(n):
        if val[i] is None: fix(i)
    return val,deep[0]
DIRS=[(1.0,0.0),(0.0,1.0),(-1.0,0.0),(0.0,-1.0)]
def make(kind,n,seed,ranks=None):
    """-> origin, target, points.  kind 0 random, 1 pairs mirrored about the direction, 2 the same point twice, 3 ranks on a half circle"""
    g=lcg(seed); o=(float(next(g)%512),float(next(g)%512)); d=DIRS[next(g)%4]; t=(o[0]+2*d[0],o[1]+2*d[1]); P=[]
    if kind==3:
        for r in ranks: P.append((o[0]+d[0]-d[1]*r/32.0,o[1]+d[1]+d[0]*r/32.0))
        return o,t,P
    while len(P)<n:
        a=(next(g)%2560-1280)/64.0; b=(next(g)%2560-1280)/64.0
        if a==0 and b==0: a=1.0
        P.append((o[0]+d[0]*a-d[1]*b,o[1]+d[1]*a+d[0]*b))
        if kind==1 and len(P)<n: P.append((o[0]+d[0]*a+d[1]*b,o[1]+d[1]*a-d[0]*b))
        if kind==2 and len(P)<n: P.append(P[-1])
    return o,t,P
