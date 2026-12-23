import shutil,os
K=os.environ['S']+'/p9_b4/k_l2/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv','HOME_CHANGE.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
os.makedirs(OUT+'/logs',exist_ok=True)
for f in ('EMU_VALID.txt','ORDER_LINK.txt'): shutil.copy(K+'ev/'+f,OUT+'/logs/'+f)
