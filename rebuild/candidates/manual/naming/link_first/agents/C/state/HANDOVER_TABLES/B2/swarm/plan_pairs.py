import csv,collections
S='SCRATCH';O=S+'/cr/tmp1/ord'
f=collections.defaultdict(list)
for r in csv.DictReader(open(O+'/KIT_FILES.tsv'),delimiter='\t'): f[r['file']].append((r['kit'],r['how']))
pos={r['kit']:(int(r['seq']),r['lane']) for r in csv.DictReader(open(O+'/ORDER.tsv'),delimiter='\t')}
P=collections.Counter()
for k,v in f.items():
    v=sorted(set(v),key=lambda x:pos[x[0]])
    for i in range(len(v)):
        for j in range(i+1,len(v)): P[v[i][0],v[j][0]]+=1
if __name__=='__main__':
    for (a,b),n in sorted(P.items(),key=lambda x:(pos[x[0][0]],pos[x[0][1]])): print(pos[a][1],a,'->',pos[b][1],b,n)
