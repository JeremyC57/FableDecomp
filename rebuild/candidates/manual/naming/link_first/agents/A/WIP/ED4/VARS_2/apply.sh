# apply.sh : all edits of E4_VARS_2 in the current tree; rows that are not in rows.txt go back to HEAD
E=$KEEP/VARS_2; for s in hdr null a b c d e t; do python3 $E/$s.py || exit 1; done
python3 - <<'P'
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
K=os.environ['KEEP']+'/VARS_2/'; R=set(open(K+'rows.txt').read().split()); A=set(re.findall(r'\b0[0-9a-f]{7}\b',' '.join(open(K+x+'.py').read() for x in ('null','a','b','c','d'))))
import glob
for a in sorted(A-R):
    if glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a): fresh(a); print('HEAD text:',a)
P
