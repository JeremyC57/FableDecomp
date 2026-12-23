import shutil,os
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(os.environ['S']+'/p9_b4/k_sa/'+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
if os.path.exists(os.environ['S']+'/p9_b4/k_sa/definers_log.txt'): shutil.copy(os.environ['S']+'/p9_b4/k_sa/definers_log.txt',OUT+'/logs/definers.txt')
# 01216730 includes the source of row 00c71cf0, so it takes the new name with it: no binder of the old name is left
p=OUT+'/TABLE_CHANGES.tsv'; s=open(p).read().split('\n'); n=0
for i,l in enumerate(s):
    q=l.split('\t')
    if q[0]=='rewitness' and q[1]=='??1CAudioContextBase_00c71cf0@@QAE@XZ': assert q[3]=='01216730'; s[i]='\t'.join(['delete',q[1],q[2],'00c71cf0','respell_batch B_SALREVERB_1: respelt in 00c71cf0; 01216730 includes that source']); n+=1
assert n==1; open(p,'w').write('\n'.join(s))
