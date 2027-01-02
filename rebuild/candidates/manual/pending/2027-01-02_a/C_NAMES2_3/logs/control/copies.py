"""copies.py : every copy of a function under one of the kit's names in the landed rows whose own text (or a file it includes outside include/) matches notes.CAND, compiled at the head of the worktree, compared with the
address the name has after the kit. Names: LEAF of src.py, the old names of HAND.tsv (no home after the kit unless notes.HOMES gives one), notes.HOMES. -> copies.txt"""
import os,re,sys,subprocess; sys.argv=['x']*3; K=os.environ['K'].rstrip('/')+'/'; sys.path[:0]=[K,os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
import copies7 as Z7; from lib7 import funcs,cat,flags; from src import LEAF; import notes as N
W=os.environ['W'].rstrip('/')+'/'; C=cat(); H={l.split('\t')[1]:None for l in open(K+'HAND.tsv').read().split('\n')[1:] if l}; H.update({v:k for k,v in LEAF.items()}); H.update(N.HOMES)
I=re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]',re.M); R=re.compile(N.CAND); X={}
def hit(p):
    if p not in X:
        t=open(p,errors='replace').read(); X[p]=False; X[p]=bool(R.search(t)) or any(hit(q) for x in I.findall(t) for q in[os.path.normpath(os.path.dirname(p)+'/'+x)] if os.path.isfile(q) and '/include/' not in q)
    return X[p]
rows=[a for a,kv in sorted(C.items()) if os.path.exists(W+'rebuild/src/compiled/'+kv['Source']) and hit(W+'rebuild/src/compiled/'+kv['Source'])]; print(len(rows),'rows',flush=True)
O=K+'copies.txt'; done={l.split('\t')[0] for l in open(O)} if os.path.exists(O) else set(); out=open(O,'a')
for a in rows:
    if a in done: continue
    o=K+'cp.obj'
    if os.path.exists(o): os.remove(o)
    subprocess.run(['timeout','200','nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+C[a]['Source'],o]+flags(a),cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
    if not os.path.exists(o): print(a,'NO OBJECT',sep='\t',file=out,flush=True); continue
    F=funcs(o); n=0
    for s in F:
        if s not in H: continue
        n+=1; use=sum(x==s for k in F for _,_,x in F[k][2]); sel='pick-any' if F[s][0]==2 else 'strong'
        if H[s] is None: v='OLD NAME'
        elif a==H[s]: v='own'
        else: e=Z7.eq(F[s][1],F[s][2],int(H[s],16)); v='DIFFERS '+str(e) if e else 'equal'
        print(a,sel,H[s],v,len(F[s][1]),'used %d'%use,s,sep='\t',file=out,flush=True)
    if not n: print(a,'none',sep='\t',file=out,flush=True)
print('#done',file=out,flush=True)
