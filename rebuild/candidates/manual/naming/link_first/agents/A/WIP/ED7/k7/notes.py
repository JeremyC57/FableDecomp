from src import IP,LZ,SB,MX
MODEL={**{a:'helper EmitIntelligentPointerDeletingDestructor in an unnamed namespace' for a in IP},**{a:'helper lzo1x_999_init_match_caller in an unnamed namespace, without extern "C"' for a in LZ},
**{a:'helpers DefineStatBarDestructor and DefineOwnerDestructor in an unnamed namespace' for a in SB},**{a:'helper MixQuadsMMX_00c6fc80 is MixQuadsMMX, in an unnamed namespace' for a in MX}}
for a in IP+SB: MODEL[a]+='; new test on the object'
BASIS={}; CALLERS=[]; HOMES={}; RELABEL={}; CAND='none'
