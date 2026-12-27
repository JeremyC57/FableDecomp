"""selback.py KIT OBJDIR: every function that is pick-any in ROW.head.obj and strong (or outside a COMDAT) in ROW.new.obj: the row's own one by the names of LEAFEQ.tsv, and every function with the same name in both objects. Expected 0, else a line in TO_STRONG.tsv (gate step 7d)."""
import os,sys
L=os.environ['L']+'/'; exec(open(L+'v12/sm/sel.py').read().split('for l in open(M')[0]); K,O=sys.argv[1:3]
D=os.environ['KITS']+'/'+K; names={}
for l in open(D+'/LEAFEQ.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and len(q[0])==8 and q[0][:2] in('00','01'): names[q[0]]=(q[1],q[2])
rows=[r.strip().split()[0] for r in open(D+'/rows.txt') if r.strip()]; back=read=0; miss=[]
pick=lambda v:v and v[0]=='comdat' and v[1]!=1
for r in rows:
    h,n=(f'{O}/{r}.{x}.obj' for x in('head','new'))
    if not(os.path.exists(h) and os.path.exists(n)): miss.append(r); continue
    a=sels(h); b=sels(n); read+=1; pairs={(s,s) for s in a if s in b and s[:1]=='?' and not s.startswith('??_')}|({names[r]} if r in names else set())
    for o,w in sorted(pairs):
        if pick(a.get(o)) and b.get(w) and not pick(b[w]): back+=1; print('BACK',r,'own' if (o,w)==names.get(r) else 'other',a[o],b[w],w[:140])
print(f'{K}: {len(rows)} rows, {read} read, {back} from pick-any to strong, {len(miss)} not read',' '.join(miss)[:1500])
