"""tabsum.py: sorts the output of tabsweep.py. One line per table: how many objects hold it, how many of them are wholly right, kinds of wrong slots.
Class A = no right copy and a slot leads to another function or to __purecall; B = the same, but another object has a right copy; C = only names without a home."""
import os,sys,glob,collections
S=os.environ['S']; T=S+'/tabsweep'; W=T+'/snap'; selfof={}
for l in open(W+'/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: selfof[p[0]]=p[1]
tab=collections.defaultdict(list); noaddr=collections.defaultdict(list)
for f in glob.glob(T+'/out_*.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[4]=='NOADDR': noaddr[p[1]].append(p[0]); continue
        tab[(p[2],p[1])].append((p[0],p[4],p[5] if len(p)>5 else ''))
R=[]; cnt=collections.Counter()
for (a,n),L in tab.items():
    good=[r for r,s,x in L if s=='OK']; sl=collections.defaultdict(set)
    for r,s,x in L:
        for y in (x.split('|') if s=='BAD' else []):
            q=y.split(':',3); sl[(int(q[0]),q[1],q[2],q[3])].add(r)
    if not sl: cnt['right']+=1; continue
    hard=[k for k in sl if k[1] in ('OTHER','PURE','STUB')]
    hg=[r for r,s,x in L if not any(':%s:'%k in x for k in ('OTHER','PURE','STUB'))]
    c='C' if not hard else ('B' if hg else 'A'); cnt[c]+=1; R.append((c,a,n,len(L),len(good),len(hg),hard,sl))
R.sort(key=lambda r:(r[0],-len(r[6]),r[1]))
with open(T+'/SUMMARY.tsv','w') as o, open(T+'/SLOTS.tsv','w') as q:
    o.write('class\ttable\tname\tobjects\tobjects_right\tobjects_without_hard_error\thard_slots\tslots_wrong\trows_with_hard_error\n'); q.write('class\ttable\tname\tslot\tkind\tfable_exe\tlanded_name\tour_name\trows\n')
    for c,a,n,k,g,h,hard,sl in R:
        rows=sorted({r for x in hard for r in sl[x]}); o.write('\t'.join(map(str,(c,a,n,k,g,h,len({x[0] for x in hard}),len({x[0] for x in sl}),','.join(rows))))+'\n')
        for x in sorted(sl): q.write('\t'.join((c,a,n,str(x[0]),x[1],x[2],selfof.get(x[2],''),x[3],','.join(sorted(sl[x])[:12])))+'\n')
print(dict(cnt),'tables without address',len(noaddr),'objects',len({r for L in tab.values() for r,_,_ in L}))
