#!/bin/bash
# hand.sh LST: HAND lines (HEAD object v. new object), all read from the kt head export
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; H=$(ls -d $L/v12/kt/head_*); D=$L/v12/df2; T=$D/nt; mkdir -p $D/obj_old $T/rebuild; ln -sfn $H/rebuild/oracles $T/rebuild/oracles; cd $H
for a in $(cat $1); do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp); mkdir -p $T/$(dirname $f); cp $D/src/$a.cpp $T/$f; done
python3 - $H $T $(cat $1) <<'P'
import sys,re,glob
H,T=sys.argv[1:3]; S={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(H+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
for a in sys.argv[3:]:
    f=glob.glob(T+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f).read(); m=re.search(r'(?m)^// Leaf: (\S+).*$',t)
    if m and m[1]!=S.get(a,m[1]): open(f,'w').write(t[:m.start()]+'// Leaf: '+S[a]+t[m.end():])
P
ln -sfn $H/tools $T/tools; ln -sfn $H/ghidra_out $T/ghidra_out; export LT=$H/tools/decomp_pipeline/linux_lane/lane_tools; OLDTREE=$H W=$T PYTHONPATH=$L/t python3 $L/v12/autohand.py $D/obj_old $D/obj $(cat $1)
