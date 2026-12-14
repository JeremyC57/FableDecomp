# notapplied.py : $S/naming/top/NOT_APPLIED.tsv = plan.py's not_applied.tsv + every group's DROPPED.tsv; a row that a later group
# carries (notes/GATES.tsv) is not listed; a row dropped by several groups keeps its last (highest group) reason
import os,glob
S=os.environ['S']; N='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming/'
done=set()
for f in glob.glob(N+'g[0-9][0-9]/GATES.tsv')+glob.glob(S+'/naming/g[0-9][0-9]/notes/GATES.tsv'): done|=set(l.split('\t')[0] for l in open(f).read().splitlines()[1:])
out={}
for l in open(S+'/naming/data/not_applied.tsv').read().splitlines()[1:]:
    q=l.split('\t'); out[(q[0],q[1])]=l
last={}
for f in sorted(glob.glob(S+'/naming/g[0-9][0-9]/DROPPED.tsv')):
    g=f.split('/')[-2]
    for l in open(f).read().splitlines()[1:]:
        a,u,w=l.split('\t',2)
        if a in done: continue
        last[a]=f'{u}\t{a}\t{g}: {w}'
byu={}
for l in list(out.values())+list(last.values()):
    u=l.split('\t')[0]
    byu[u]=l if u not in byu else byu[u]+' ;; '+l.split('\t',2)[2]
rows=sorted(byu.values())
os.makedirs(S+'/naming/top',exist_ok=True); open(S+'/naming/top/NOT_APPLIED.tsv','w').write('unit\taddress\treason\n'+'\n'.join(rows)+'\n'); print(len(rows),'units not applied')
