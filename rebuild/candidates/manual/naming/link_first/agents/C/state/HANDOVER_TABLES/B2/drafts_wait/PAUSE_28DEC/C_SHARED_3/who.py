"""who.py: s3/new.tsv: for each address and each new name: landed rows whose object (census cache) refers to the address or uses / defines the name; and other homes of the name in the tables"""
import os,sys,re,collections
S=os.environ['S']; L=os.environ['L']; T=L+'/tree'; sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
N=dict(l.rstrip('\n').split('\t') for l in open(L+'/s3/new.tsv')); P,miss=CP.pairs(T,S+'/census/cache'); print('rows',len(P),'missing',len(miss)); by={n:a for a,n in N.items()}
U=collections.defaultdict(lambda:collections.defaultdict(set)); O=collections.defaultdict(set)
for r,p in P.items():
    if '#' in r: continue
    for n,x in p:
        if x in N: U[x][n].add(r)
        if n in by and x!=by[n]: O[n].add((r,x))
for a,n in N.items():
    print('==',a,n[:110])
    for m,rs in sorted(U[a].items()): print('   ','NEW NAME' if m==n else 'other name',m[:120],'|',len(rs),' '.join(sorted(rs)[:14]))
    for r,x in sorted(O[n])[:6]: print('    NAME GOES ELSEWHERE',r,x)
for f in('self_symbols','descriptive_names','reloc_bindings'):
    for l in open(T+f'/rebuild/oracles/{f}.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t'); s,a=(q[1],q[0]) if f!='reloc_bindings' else (q[0],q[1])
        if s in by and a!=by[s]: print('OTHER HOME',f,a,s[:100])
