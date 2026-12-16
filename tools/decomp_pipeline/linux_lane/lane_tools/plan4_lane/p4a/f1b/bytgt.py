import sys,re
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
rows=[l.split('\t')[0] for l in open(S+'/p4a/f1b/binders.tsv') if not l.startswith('#')]+['00948d40','00944470']
ent=CP.catalog('.'); P,miss=CP.pairs('.',S+'/census/cache',ent=ent)
print('MISS',' '.join(miss))
for a in rows:
    hits=sorted((r,sym) for r,pr in P.items() if not r.endswith('#self') for (sym,t) in pr if t==a and r!=a)
    print(a,'TGT', '; '.join('%s:%s'%h for h in hits))
