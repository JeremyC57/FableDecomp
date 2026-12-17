import sys, os, re, collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as C
S=os.environ['S']; R=S+'/p4b/r7fix12'
local=open(S+'/p4b/r7fix11/local_only22.txt').read().split()
wait_rows=['006f2760','006f27b0','00813530','0059b5d7','005f9e60','005f9ea5','00a617e0','00ad6740']
wait_tg=['006f0c70','006f0cf0','00813200','0059af83','005f8992','005f89b7','00a614b0','00ad5630']
P,miss=C.pairs('.',S+'/census/cache')
B=C.binders(P)
bytgt=collections.defaultdict(set)
for (s,t),rs in B.items(): bytgt[t]|={(r,s) for r in rs}
ss={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
kit=set(local)|set(wait_rows)
print('cache miss among kit:',[a for a in kit if a in miss])
isb=lambda s: s.startswith('?_M_lower_bound@') or s.startswith('?_M_upper_bound@')
nb=lambda s: 'PAU_Rb_tree_node_base@' in s
out=open(R+'/tiptable.tsv','w')
coupled=set()
for o in sorted(kit):
    for s,t in P.get(o,[]):
        if not isb(s): continue
        others={r for r,s2 in bytgt[t]}-kit-{t}
        sp={s2 for r,s2 in bytgt[t]}
        out.write('\t'.join([o,t,'NB' if nb(s) else 'LT',str(len(sp)),','.join(sorted(others)) or '-',s[:150]])+'\n')
        if others and nb(s): coupled|=others
out.close()
print('outside binders of kit-bound bound targets (NB lines):',sorted(coupled))
for t in wait_tg: print('tg',t,ss.get(t,'-')[:160], sorted({(r,'NB' if nb(s) else 'LT') for r,s in bytgt[t]}))
