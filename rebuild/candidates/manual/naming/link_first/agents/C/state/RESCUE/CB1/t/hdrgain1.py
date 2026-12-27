"""hdrgain1.py SRCDIR[:INCDIR] ...: before the build: classes a row defines itself although a shared header of that name exists (header policy of hdr_gate.py) and that HEAD's text of the row does not have. GAIN lines put the row into LEFT.tsv at the build: include the header."""
import os,sys,subprocess,glob
from pathlib import Path
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline'); os.chdir(W)
import verify_and_land as V
P={}
for l in subprocess.run(['git','ls-tree','-r','--name-only',os.environ.get('BASEREF','origin/FullDecomp-C'),'rebuild/src/compiled'],capture_output=True,text=True).stdout.split():
    if l.endswith('.cpp'): P[l[-12:-4]]=l
for x in sys.argv[1:]:
    s,_,inc=x.partition(':'); roots=[Path(W+'/rebuild/include')]+[Path(p) for p in inc.split(',') if p]; n=g=0
    for f in sorted(glob.glob(s+'/*.cpp')):
        a=os.path.basename(f)[-12:-4]; n+=1; new=set(V.shared_header_redefinitions(open(f,encoding='utf-8',errors='replace').read(),roots))
        if not new: continue
        h=subprocess.run(['git','show',os.environ.get('BASEREF','origin/FullDecomp-C')+':'+P[a]],capture_output=True).stdout.decode('utf-8','replace') if a in P else ''
        d=sorted(new-set(V.shared_header_redefinitions(h,roots)))
        if d: g+=1; print('GAIN',a,d)
    print(s.replace(os.environ['S'],'$S'),n,'sources',g,'gain')
