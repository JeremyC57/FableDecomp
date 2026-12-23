import shutil,os
K=os.environ['S']+'/p9_b4/k_last/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
import hashlib
def stage(p,d,op,was=''):
    q=OUT+'/stage/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(d)
    s=open(OUT+'/FILES.tsv').read()
    if p not in s: open(OUT+'/FILES.tsv','a').write('\t'.join((p,hashlib.sha1(d).hexdigest(),str(d.count(b'\n')),'stage/'+p,op,was))+'\n')
# the new shared header (the builder writes no line for a new file)
h='CCharString_TextEqualsExpanded.h'; stage('rebuild/include/engine/'+h,open(K+'hd/engine/'+h,'rb').read(),'add')
shutil.copy(K+'DESCRIPTIVE.tsv',OUT+'/DESCRIPTIVE.tsv')
