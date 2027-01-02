import os,collections,csv
W=os.environ['W']; L=W+'/rebuild/candidates/manual/naming/link_first/coordinator/DOUBLE_DEFS_2026-12-23.tsv'
R=[l.rstrip('\n').split('\t') for l in open(L,encoding='latin1') if not l.startswith('#')]; h=R[0]; R=[dict(zip(h,r)) for r in R[1:]]
D={}
for l in open('w/J/DUPJ.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); D[q[0]]=q
H={l.split('\t')[0] for l in open('w/J/DUPH.tsv',encoding='latin1')}
c=collections.Counter(); show=[]
M=set()
for r in R:
    n=len([x for x in r['strong_in'].split(',') if x])
    if n<2: continue
    M.add(r['name'])
    st='not double strong on 29 Dec' if r['name'] not in D else 'DUPH' if r['name'] in H else D[r['name']][2]
    c[r['what'],r['same_bytes'],st]+=1
    if r['same_bytes']=='no' and st not in('DUPH',): show.append((st,r['home_rows'],r['strong_in'][:60],r['name'][:90],r['source_changed_since'][:40]))
for k,v in c.most_common(): print(v,*k,sep='\t')
print('only mine',len(set(D)-M)); c2=collections.Counter(D[x][2] for x in set(D)-M); print(c2)
open('w/J/dupcmp.tsv','w').write('\n'.join('\t'.join(t) for t in sorted(show))+'\n')
for t in sorted(show)[:0]: print(t)
