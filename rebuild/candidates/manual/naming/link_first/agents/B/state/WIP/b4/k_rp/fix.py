import shutil,os
K=os.environ['S']+'/p9_b4/k_rp/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv'):
    if os.path.exists(K+f): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
if os.path.exists(K+'definers_log.txt'): shutil.copy(K+'definers_log.txt',OUT+'/logs/definers.txt')
