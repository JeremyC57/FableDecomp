"""refs.py NAMEPART... : landed rows whose census object refers to a name that contains one of the parts (undefined names), from the census cache"""
import os,sys
W=os.environ['W'];sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline'];os.chdir(W)
import census_pairs as CP
P,_=CP.pairs(W,os.environ['CENSUS_CACHE'],ent=CP.catalog(W))
for k,v in P.items():
    s=repr(v)
    for p in sys.argv[1:]:
        if p in s and not k.endswith('#self'): print(p[:50],k,[x for x in (v if isinstance(v,(list,set,tuple)) else [v]) if p in repr(x)][:3])
