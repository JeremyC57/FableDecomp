# thinmodel.py KIT : landed rows outside the kit whose file only includes a source the kit changes -> extra/KIT/MODEL.tsv (respell_batch --model: their unchanged self is the pair; a changed header reaches them as well as their parent)
import sys,os,re,subprocess
sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as NS
L=os.environ['L']; K=sys.argv[1]; rows=set(open(L+'/r/%s/in.txt'%K).read().split()); lr=NS.landed_rows()
F={f[-12:-4]:f for f in (l.strip() for l in open(L+'/r/files.txt'))}; out={}
for a in sorted(rows):
    for x in NS.includers_of(F[a][len('rebuild/src/compiled/'):],lr):
        x=str(x).lower()
        if x not in rows: out.setdefault(x,a)
k=L+'/r/%s/keep.txt'%K   # 2026-12-28: rows of the kit without any edit (their test includes a test the kit changes; include_gate.py wants them as owners): the builder drops them without a line here
out.update({a:'-' for a in (open(k).read().split() if os.path.exists(k) else []) if a in rows})
open(L+'/extra/%s/MODEL.tsv'%K,'w').write('address\tparent\n'+''.join('%s\t%s\n'%q for q in sorted(out.items())))
print(len(out),'thin rows of',len(set(out.values())),'kit rows')
