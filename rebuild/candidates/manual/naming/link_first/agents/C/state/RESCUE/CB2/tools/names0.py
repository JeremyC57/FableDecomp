# names0.py KIT : r/KIT/try.out (own function's new name) against the landed own names (census) -> r/KIT/HAND0.tsv (row old new row) and new_names.tsv
import sys,os,re
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
K=sys.argv[1]; R=os.environ['L']+'/r/'+K+'/'; N={}; M={}
for f in ('try.out','tall.out'):
    if os.path.exists(R+f):
        for l in open(R+f,errors='replace'):
            m=re.match(r'([0-9a-f]{8}) EQUAL (\S+)(.*)',l)
            if m: N[m[1]]=m[2]; M[m[1]]=[m[2]]+m[3].replace('|',' ').split()
ent=CP.catalog('.'); P,m=CP.pairs('.',os.environ['CENSUS_CACHE'],addrs=set(N),ent=ent); print('no census',m)
h=open(R+'HAND0.tsv','w'); n=open(R+'new_names.tsv','w'); k=0
for a in sorted(N):
    o=P.get(a+'#self')
    if o and o.lstrip('_') in [x.lstrip('_') for x in M[a]]: N[a]=o      # two equal functions in the object: the landed name is one of them
    if o and o.lstrip('_')!=N[a].lstrip('_') : h.write('\t'.join((a,o,N[a],a))+'\n'); n.write('%s\t%s\n'%(a,N[a])); k+=1; print(a,o,N[a])
print(len(N),'rows',k,'renamed')
