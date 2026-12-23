import shutil,os
K=os.environ['S']+'/p9_b4/k_chk/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
# landed rows outside the kit that include a kit row's file: one unit for the link check (gate steps 6b, 7b)
import re
p=OUT+'/OPTION_S.tsv'; s=open(p).read().rstrip('\n'); have={l.split('\t')[0] for l in s.split('\n')}
for l in open(K+'OPT_OUT.tsv').read().split('\n'):
    if l and l.split('\t')[0] not in have: s+='\n'+l
open(p,'w').write(s+'\n')
shutil.copy(K+'HOME_CHANGE.tsv',OUT+'/HOME_CHANGE.tsv')
