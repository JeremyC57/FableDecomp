"""classify.py: all.pkl -> work/copy.pkl, one record per copy: verdict, shape, reach, flags of the row; prints the counts.
 --break: changes one byte of one equal copy, one reference of another, and one spelling; each must leave 'equal' (exit 1 if not)."""
import pickle,collections as C,hashlib,sys,os,re
S=os.environ['S']; H=S+'/research/RS4/'
def addrs():
    A=C.defaultdict(set)
    for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
        a,n=l.rstrip('\n').split('\t')[:2]; A[n].add(a)
    B=C.defaultdict(C.Counter)
    for i,l in enumerate(open(S+'/lanes/LK2/out4/uses_all.tsv',errors='replace')):
        w=l.rstrip('\n').split('\t')
        if i and w[3]=='row': B[w[0]][w[6]]+=1
    for n in B:
        if n not in A: A[n]=set(B[n])
    return A
norm=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
def verdict(h,x,A):
    if x[0]!=h[0] or [t[:2] for t in x[1]]!=[t[:2] for t in h[1]]: return 'other bytes'
    if x[1]==h[1]: return 'equal'
    for p,q in zip(h[1],x[1]):
        if p[2]!=q[2] and not (len(A.get(p[2],()))==1 and A[p[2]]==A.get(q[2])): return 'other names'
    return 'other spelling'
def run(D,home,A):
    R=[]
    for n,o in D.items():
        h=o.get(home[n])
        for ob,x in o.items():
            if ob==home[n]: continue
            v=verdict(h,x,A) if h else 'no home'
            R.append((n,home[n],ob,v,hashlib.md5(repr(x[:2]).encode()).hexdigest()[:8],x[3],x[2],h[2] if h else -1,len(x[0]),len(h[0]) if h else 0))
    return R
if __name__=='__main__':
    D,home,self_,par=pickle.load(open(H+'work/all.pkl','rb')); A0=addrs()
    A={}
    for n,v in A0.items(): A.setdefault(norm(n),v)
    R=run(D,home,A)
    if '--break' in sys.argv:
        E=[r for r in R if r[3]=='equal' and len(D[r[0]][r[2]][1])>1]; import random; random.seed(1); bad=0
        for r in random.sample(E,200):
            x=D[r[0]][r[2]]; h=D[r[0]][home[r[0]]]
            b=bytearray(x[0]); b[0]^=1; t=list(x[1]); t[0]=(t[0][0],t[0][1],'?somebody_else@@YAXXZ')
            s=list(x[1]); q=s[-1]; s[-1]=(q[0],q[1],re.sub(r':\w{10}>',':0000000000>',q[2]) if q[2][0]=='<' else q[2]+'+4')
            bad+=(verdict(h,(bytes(b),x[1]),A)=='equal')+(verdict(h,(x[0],tuple(t)),A)=='equal')+(q[2]!=s[-1][2] and verdict(h,(x[0],tuple(s)),A)=='equal')
        print('600 deliberate mistakes in 200 equal copies, not found:',bad); sys.exit(bad>0)
    fl={}
    for l in open(S+'/lanes/LK2/lp4/rows.tsv'):
        w=l.rstrip('\n').split('\t'); fl[w[0]]=(w[3],w[2])
    pickle.dump((R,fl),open(H+'work/copy.pkl','wb'))
    print(C.Counter(r[3] for r in R)); print(len({r[0] for r in R if r[3] not in('equal','other spelling')}))
    X=[r for r in R if r[3] not in('equal',)]
    print('by reach',C.Counter((r[3],r[5]) for r in X)); print('home sel',C.Counter((r[7],r[6]) for r in X))
    print('flags differ',sum(fl[r[1]]!=fl[r[2]] for r in X))
    K=C.defaultdict(lambda:C.Counter())
    for r in X: K[r[0]][r[4]]+=1
    print('distinct (function,shape):',sum(map(len,K.values())))
    t=0;c=C.Counter({(n,s):k for n in K for s,k in K[n].items()})
    for i,(k,v) in enumerate(c.most_common()):
        t+=v
        if i in(9,19,49,99,199,499,999): print(i+1,'shapes',t)
