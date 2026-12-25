# aphdr.py KIT: puts whole headers of in/KIT/hdr into the tree (line ends as there), then apsrc.py; new headers (in/KIT/NEW) and the bookings of NOHOME.add stand in the throwaway commit already
import os,sys,subprocess,hashlib
K=sys.argv[1]; I=os.environ['L']+'/in/'+K+'/'; os.chdir(os.environ['W']); new=open(I+'NEW').read().split() if os.path.exists(I+'NEW') else []
BASE=dict(l.split('\t') for l in open(I+'hdr.base').read().split('\n') if l) if os.path.exists(I+'hdr.base') else {}
for h in sorted(os.listdir(I+'hdr')) if os.path.isdir(I+'hdr') else []:
    q='rebuild/include/engine/'+h
    if q in new: continue
    o=open(q,'rb').read()
    if h in BASE and hashlib.sha1(o).hexdigest()!=BASE[h]: sys.exit('HEADER MOVED AT HEAD: %s (in/%s/hdr was cut from another text)'%(h,K))
    b=open(I+'hdr/'+h,'rb').read().replace(b'\r\n',b'\n'); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b; assert b!=o,q; open(q,'wb').write(b)
import shutil
if os.path.exists(I+'HOME_CHANGE.tsv'): shutil.copy(I+'HOME_CHANGE.tsv',os.environ['L']+'/b/'+K+'/')   # the builder reads it (AUTHOR_FILES)
sys.exit(subprocess.call(['python3',os.environ['L']+'/tools/apsrc.py',K]))
