import shutil,os
K=os.environ['S']+'/p9_b4/k_pf/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
for f in ('HOME_CHANGE.tsv',): shutil.copy(K+f,OUT+'/'+f)
