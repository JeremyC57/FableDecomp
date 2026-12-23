# may.sh kNN.. : B4's maylist.py on my trial (kNN/l) or built (kNN/out/_work/obj) objects
cd LANEROOT/p9_b6; for k in "$@"; do D=$k/may; rm -rf $D; mkdir -p $D/h $D/n
for f in $k/thin/*.cpp; do a=$(basename $f .cpp); o=$k/out/_work/obj; if [ -f $o/$a.new.obj ]; then ln -s $PWD/$o/$a.head.obj $D/h/$a.obj; ln -s $PWD/$o/$a.new.obj $D/n/$a.obj; else ln -s $PWD/$k/l/h/$a.obj $D/h/$a.obj; ln -s $PWD/$k/l/n/$a.obj $D/n/$a.obj; fi; done
python3 - $k <<'P'
import sys
P='LANEROOT/p9_b6/'; k=sys.argv[1]; S={}
for l in open(P+'wt3/rebuild/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t'); S[p[0]]=p[1] if len(p)>1 else ''
H={q[0]:(q[1],q[2]) for q in (l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:]) if len(q)>3 and q[0]==q[3]}
import os
with open(P+k+'/may/own.tsv','w') as o:
    for f in sorted(os.listdir(P+k+'/thin')):
        a=f[:8]; h,w=H.get(a,(S.get(a,''),S.get(a,''))); 
        if w: o.write(f'{a}\t{h}\t{w}\n')
        else: print(k,a,'no self')
P
python3 ../p9_b4/tools/maylist.py $PWD/$D; done
