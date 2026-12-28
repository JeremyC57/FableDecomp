import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import re; from sweep import *
V=sorted(set(re.findall(r'FABLE_RETAIL_[A-Z0-9_]+',open(L+'tree/rebuild/include/engine/CVectorMap.h').read())))
n=500
for sw in [('-x',v) for v in V]+[(v,) for v in V]+[('-x',v,'FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN') for v in V]:
    n+=1; r=one(sw,'f1','/O2 /Oy',str(n)); print(sw,r,flush=True)
