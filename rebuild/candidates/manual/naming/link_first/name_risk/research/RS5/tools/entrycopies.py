from copies import *
mv=collections.defaultdict(set)
for r in tsv(OUT+'/cut/moved.tsv'): mv[(bl(r[4]),r[5])].add(r[0])
C=tsv(ME+'/CALLS.tsv')
out=open(ME+'/work/ENTRYCOPIES.tsv','w')
for i,r in enumerate(C):
    c=collections.Counter()
    if not r[3]:
        print(i,"","unread",sep="\t",file=out); continue
    for o in sorted(mv.get((bl(r[1]),r[3]),())):
        k=cmp(o,r[1],int(r[3],16)); c['%s %s'%(k[1],k[0])]+=1
    print(i,r[3],'; '.join('%s x%d'%kv for kv in c.most_common()),sep='\t',file=out)
