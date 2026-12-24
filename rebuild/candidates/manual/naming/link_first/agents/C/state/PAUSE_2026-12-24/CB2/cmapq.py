import sys,os,pickle,collections
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
f=os.environ['L']+'/census.pkl'
if os.path.exists(f): P=pickle.load(open(f,'rb'))
else: P,m=CP.pairs(os.environ['S']+'/wt_cb2_h',os.environ['CENSUS_CACHE']); pickle.dump(P,open(f,'wb'))
B=collections.defaultdict(set)
for k,v in P.items():
    if k.endswith('#self'):
        if v and sys.argv[1] in v: B[(v,k[:8])].add('SELF')
        continue
    for s,t in v:
        if sys.argv[1] in s: B[(s,t)].add(k)
if len(sys.argv)>2: open(sys.argv[2],'w').write('new\ttarget\n'+''.join('%s\t%s\n'%k for k in sorted(B)))
for k in sorted(B,key=lambda x:x[1]): print(k[1],k[0],','.join(sorted(B[k]))[:120])
