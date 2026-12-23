import shutil,os
K=os.environ['S']+'/p9_b4/k_lib/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
shutil.copy(K+'VT_GONE.tsv',OUT+'/VT_GONE.tsv')
import hashlib
# the new shared headers (the builder writes no line for a new file)
for h in ['PKCWideString','CSoundEmitter']:
    p='rebuild/include/libpk/'+h+'.h'; d=open(K+'hd/libpk/'+h+'.h','rb').read(); q=OUT+'/stage/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(d)
    s=open(OUT+'/FILES.tsv').read()
    if p not in s: open(OUT+'/FILES.tsv','a').write('\t'.join((p,hashlib.sha1(d).hexdigest(),str(d.count(b'\n')),'stage/'+p,'add',''))+'\n')
shutil.copy(K+'DESCRIPTIVE.tsv',OUT+'/DESCRIPTIVE.tsv')
os.makedirs(OUT+'/logs',exist_ok=True); shutil.copy(K+'K_LIBPK_getchk_00c174a0.txt',OUT+'/logs/GETCHECKED_00c174a0.txt')
# landed unwind rows outside the kit that include a kit row's file: one unit for the link check (gate steps 6b, 7b)
p=OUT+'/OPTION_S.tsv'; s=open(p).read().rstrip('\n'); have={l.split('\t')[0] for l in s.split('\n')}
for l in open(K+'OPT_OUT.tsv').read().split('\n'):
    if l and l.split('\t')[0] not in have: s+='\n'+l
open(p,'w').write(s+'\n')
