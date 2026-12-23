"""dt9.py : the nine remaining tree-destructor pairs: order test and callers (as in RTREE_1): container ctor directly before the higher address?"""
import os,sys,re,glob,struct,bisect,subprocess
K=os.environ['KEEP']+'/RTREE_1/'; exec(open(K+'pairs.py').read().split("for e,v in G.items():\n    v.sort()")[0])
P='0048d6e0 0048d770 004ac4e0 004ad1d0 004ae6c0 004ae710 0056a320 0056a5c0 0056e450 0056e4e0 005e2980 005e30c0 006f4df0 006f5040 00783e60 00783ff0 00825830 00825f20'.split()
for e,v in G.items():
    if any(a in P for a in v):
        v=sorted(v); print('==',e,nm(e)[:90],v)
        for a in v:
            i=bisect.bisect_left(ks,a); print('  ',a,'prev',[(k,nm(k)[:95]) for k in ks[i-2:i]],'next',ks[i+1],'|',new[a][:40] if a in new else '-')
print(subprocess.run([sys.executable,os.environ['KEEP']+'/xr.py']+P,capture_output=True,text=True).stdout)
