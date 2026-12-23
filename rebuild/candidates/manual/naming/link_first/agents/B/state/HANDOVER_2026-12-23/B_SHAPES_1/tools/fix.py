import shutil,os
K=os.environ['S']+'/p9_b4/k_o10/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
shutil.copy(K+'HOME_CHANGE.tsv',OUT+'/HOME_CHANGE.tsv')
