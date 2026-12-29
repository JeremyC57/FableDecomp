import sys,os,collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import inretail as R
S=os.environ['S']; O=S+'/lanes/LK2/lp5/obj/'; P=[l.rstrip('\n').split('\t') for l in open(S+'/oc/pairs_new.tsv')]
memo={}
def fn(a):
    if a not in memo:
        try: memo[a]={n:(bytes(c),tuple((o,t) for o,_,t in r)) for n,c,r in R.functions(O+a+'.obj','')}
        except Exception as e: memo[a]=None
    return memo[a]
def norm(x):
    c,r=x; m={i for o,_ in r for i in range(o,o+4)}; return bytes(0 if i in m else b for i,b in enumerate(c)),r
c=collections.Counter(); out=[]
for x in P:
    h,k,f=x[1:4]; A,B=fn(h),fn(k)
    if B is None or f not in B: v='copy gone'
    elif A is None: v='home object missing'
    elif f not in A: v='home object does not define the name'
    elif norm(A[f])==norm(B[f]): v='equal to the home after all'
    else: v='differs'
    c[(x[0],v)]+=1; out.append(x+[v])
for q in sorted(c.items()): print(q)
open(S+'/oc/pairs_new2.tsv','w').write('\n'.join('\t'.join(x) for x in out)+'\n')
w=[x for x in out if x[0]=='WRONG' and x[7]=='differs']; print(len(w)); [print(x[1],x[2],x[3][:90],x[5]) for x in w[:60]]
nd=collections.Counter((x[1],x[3][:80]) for x in out if x[7].startswith('home object does')); print(nd.most_common(10))
