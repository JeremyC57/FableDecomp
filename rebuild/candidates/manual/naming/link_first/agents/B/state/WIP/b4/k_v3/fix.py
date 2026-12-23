import shutil,os
K=os.environ['S']+'/p9_b4/k_v3/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv'):
    if os.path.exists(K+f): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
