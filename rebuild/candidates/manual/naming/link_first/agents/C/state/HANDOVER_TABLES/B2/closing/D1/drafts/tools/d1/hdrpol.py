"""hdrpol.py KIT: the builder's header policy (hdr_gate.warnings) on the inputs of a kit, with the kit's new headers in place (tree nv/vtp/KIT/t)"""
import os,sys,re
L=os.environ['L']; K=sys.argv[1]; H=L+'/ht/'; T=L+'/nv/vtp/'+K+'/t/'; LT=os.environ['LT']; sys.path[:0]=[LT+'/coordinator/kit',LT+'/naming_batch',H+'tools/decomp_pipeline']
import hdr_gate as HG, verify_and_land as V, census_pairs as CP
from pathlib import Path
V.shared_header_roots=lambda *a:[Path(H+'rebuild/include'),Path(T+'rebuild/include')]
cat=CP.catalog('.'); n=0
for r in open(L+'/in/'+K+'/rows.txt').read().split():
    p='rebuild/src/compiled/'+cat[r]['Source'].replace('\\','/'); m=cat[r].get('Module','')
    for g in sorted(HG.warnings(open(L+'/in/'+K+'/src/'+r+'.cpp').read(),p,m)-HG.warnings(open(p,errors='replace').read(),p,m)): n+=1; print(r,g)
print('HDRPOL',K,n)
