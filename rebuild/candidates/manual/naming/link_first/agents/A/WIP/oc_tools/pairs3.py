import sys,os,collections
from multiprocessing import Pool
sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/coordinator','tools/decomp_pipeline/linux_lane/lane_tools/pk_all']; import inretail as R, pk_all as P
S=os.environ['S']; O=S+'/lanes/LK2/lp5/obj/'
def fn(a):
    try: return {n:(bytes(0 if any(o<=i<o+4 for o,_,_ in r) else b for i,b in enumerate(c)),tuple((o,t) for o,_,t in r)) for n,c,r in R.functions(O+a+'.obj','')}
    except Exception: return None
def need(q):
    a,fs=q; d=fn(a)
    if d is None: return a,None,{}
    u={}
    try:
        syms,secs,raw,relocs=P.coff(O+a+'.obj'); refs=[(k,n) for k in range(1,len(secs)) if secs[k]['name'][:6]!='.debug' for _,n,_ in relocs(k)]
        for f in fs:
            al={s['name'] for s in syms.values() if 'tag' in s and syms.get(s['tag'],{}).get('name')==f}|{f}; me={s['sec'] for s in syms.values() if s['name']==f}; u[f]=any(n in al and k not in me for k,n in refs)
    except Exception as e: pass
    return a,{f:d.get(f) for f in fs},u
if __name__=='__main__':
    L=[l.rstrip('\n').split('\t') for l in open('rebuild/oracles/link_order_first.tsv')]; N=[l.rstrip('\n').split('\t') for l in open(S+'/oc/pairs_new2.tsv')]
    N=[[x[1],x[2],x[3],'not decided',''] for x in N if x[7]=='differs']; ring={tuple(l.split('\t')[:2]) for l in open('rebuild/oracles/link_order_rings.tsv')}
    W=collections.defaultdict(set)
    for x in L[1:]+N: W[x[0]].add(x[2]); W[x[1]].add(x[2])
    with Pool(3) as p: D={a:(d,u) for a,d,u in p.imap_unordered(need,sorted(W.items()),chunksize=60)}
    c=collections.Counter(); keep=[]; gone=[]
    for x in L[1:]:
        h,k,f=x[:3]; A=D[h][0]; B=D[k][0]
        v='no object of the '+('home' if A is None else 'copy row') if A is None or B is None else 'copy gone' if B[f] is None else 'home does not define it' if A[f] is None else 'equal' if A[f]==B[f] else 'differs'
        c[v,x[3]]+=1; (gone if v in('copy gone','equal') else keep).append(x)
    for q in sorted(c.items()): print(q)
    for x in N: x[4]=str(D[x[1]][1].get(x[2],False))
    print('new',len(N),collections.Counter(x[4] for x in N))
    new=[x for x in N if tuple(x[:2]) not in ring]
    open(S+'/oc/lof_new.tsv','w').write('\n'.join('\t'.join(x) for x in [L[0]]+keep+new)+'\n'); open(S+'/oc/lof_gone.tsv','w').write('\n'.join('\t'.join(x) for x in gone)+'\n'); print(len(L)-1,'->',len(keep),'+',len(new))
