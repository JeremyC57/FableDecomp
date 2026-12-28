import glob,collections,re,json,os
C='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cps/';CP=C+'../cp/';R=collections.defaultdict(list);N={};n=u=eq=0;un=set()
for f in glob.glob(C+'sl_random/sl/*.out')+glob.glob(C+'sl/*.out'):
    for l in open(f):
        if l.startswith('READ ALL'):n+=int(l.split()[2]);continue
        if l.startswith('EQUAL'):eq+=1;continue
        q=l.rstrip('\n').split('\t')
        if len(q)>5:
            if q[4].startswith('USED'):R[q[0]].append(q);N[q[1]]=q[6]
            else:u+=1
print('rows read',n,'equal copies',eq,'unused wrong',u)
pair={'00cdf160','00cddb10','004ab170','006e7bd0','006e7b80'}
T=collections.defaultdict(set)
for l in open(CP+'THIN_HOSTS.tsv'):h,t=l.split()[:2];T[t].add(h)
H={h for v in T.values() for h in v}
P={l.split('\t')[0] for f in glob.glob(CP+'in/P0*.tsv') for l in open(f)}
print('rows with wrong used',len(R),'copies',sum(map(len,R.values())),'homes',len(N));left=[r for r in R if r not in P];po=[r for r in left if all(q[1] in pair for q in R[r])]
print('after pilot',len(left),'pair only',len(po),'thin',sum(r in T for r in left if r not in po),'hosts',sum(r in H for r in left if r not in po))
c=collections.Counter(h for r in left for h in {q[1] for q in R[r]})
for h,k in c.most_common(60)[15:]:print(k,h,N[h][:90])
b=collections.Counter(r[:3] for r in left);print(sorted(b.items()))
open(CP+'mech/all.txt','w').write('\n'.join(sorted(r for r in left if r not in po and r not in T and r not in H))+'\n')
open(CP+'mech/hosts.txt','w').write('\n'.join(sorted(r for r in left if r not in po and r in H))+'\n')
with open(CP+'ALL_WRONG.tsv','w') as o:
    for r in sorted(R):
        for q in R[r]:o.write('\t'.join(q)+'\n')
