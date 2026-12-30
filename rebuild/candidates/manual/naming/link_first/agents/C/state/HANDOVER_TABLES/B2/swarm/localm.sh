#!/bin/bash
# localm.sh KIT INPUT: local_models.py (coordinator/kit) on a PREPARED input: a stage of links to its row sources at their places in the checkout. Exit = the tool's.
S=SCRATCH; cd /home/user/FableDecomp || exit 1; I=$(cd "$2" && pwd) || exit 1; D=$S/swarm/lmstage/$1; mkdir -p $D
python3 - "$I" "$D" <<'P'
import glob,os,subprocess,sys
I,D=sys.argv[1:]; at={}
for p in subprocess.run(['git','ls-files','rebuild/src'],capture_output=True,text=True).stdout.split(): at.setdefault(os.path.basename(p).lower()[-12:],[]).append(p)
n=0
for f in glob.glob(I+'/src/*.cpp'):
    L=at.get(os.path.basename(f).lower()[-12:],[])
    if not L: L=['rebuild/src/new/'+os.path.basename(f)]; print('NEWROW',L[0])
    if len(L)!=1: sys.exit('STOP place of %s: %s'%(f,L))
    t=os.path.join(D,'stage',L[0]); os.makedirs(os.path.dirname(t),exist_ok=True)
    if os.path.lexists(t): os.remove(t)
    os.symlink(f,t); n+=1
print('LINKED',n)
P
[ $? = 0 ] || exit 1
nice python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D
