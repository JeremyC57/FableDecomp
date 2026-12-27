import collections,re
S='/tmp/claude-0/s/912842151751/scratchpad/'
T=[l.rstrip('\n').split('\t') for l in open(S+'research/sweep/GROUPS2.tsv')]
T=[q for q in T if len(q)>9]
A=[q for q in T if q[2]=='ACTION']; R={}
for q in A:
    for r in q[9].split(','): R.setdefault(r,[]).append(q)
oth=collections.defaultdict(list)
for q in T:
    if q[2]!='ACTION':
        for r in q[9].split(','):
            if r in R: oth[r].append(q)
p={}
def F(x):
    while p.setdefault(x,x)!=x: x=p[x]
    return x
for q in A:
    for r in q[9].split(','): p[F(r)]=F(q[5])
C=collections.defaultdict(list)
for q in A: C[F(q[5])].append(q)
comp=sorted(C.values(),key=lambda v:(min(q[0] for q in v),-len({r for q in v for r in q[9].split(',')})))
print(len(comp),'components; sizes',collections.Counter(len({r for q in v for r in q[9].split(',')}) for v in comp).most_common(12))
print('biggest',[(len(v),len({r for q in v for r in q[9].split(',')}),v[0][6]) for v in comp[:4]])
by=collections.Counter()
for v in comp: by[(min(q[0] for q in v),)]+=len({r for q in v for r in q[9].split(',')})
print(by)
oc=collections.Counter((q[1],q[2],q[5],q[6]) for r in oth for q in oth[r]); print('other tables in these rows',len(oth),'rows'); print(*oc.most_common(25),sep='\n')
K=[]; lim={'1':130,'2':80,'3':90}
for o in '123':
    cur=[]; 
    for v in [v for v in comp if min(q[0] for q in v)==o]:
        rs={r for q in v for r in q[9].split(',')}
        if cur and len(cur)+len(rs)>lim[o]: K.append((o,cur)); cur=[]
        cur=cur+sorted(rs)
    if cur: K.append((o,cur))
D=S+'lanes/CB2/r/C_ACTFAM/'
with open(D+'kits.tsv','w') as f:
    for i,(o,rs) in enumerate(K,1):
        print('C_ACTION_%d order %s rows %d tables %d'%(i,o,len(rs),len({q[5] for r in rs for q in R[r]}))); 
        for r in rs: f.write('C_ACTION_%d\t%s\t%s\n'%(i,r,','.join(sorted({q[6][4:].replace('@@6B@','') for q in R[r]}))))
