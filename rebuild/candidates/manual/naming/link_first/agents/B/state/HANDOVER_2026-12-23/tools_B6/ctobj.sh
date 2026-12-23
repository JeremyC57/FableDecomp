# ctobj.sh KDIR NEWOBJ_DIR [LINES [HAND]] : gate step 4c (calltargets.py) on trial objects, before the build, with the kit's new selves (HAND.tsv); run in the tree that holds the kit's header edits (env3)
source LANEROOT/p9_b6/env3; K=$1; H=${4:-$K/HAND.tsv}; D=$K/ctk; rm -rf $D; mkdir -p $D/o; ls $K/thin | cut -c1-8 > $D/rows.txt; for a in $(cat $D/rows.txt); do cp $2/$a.obj $D/o/; done
[ -f $K/CALLTARGET_OK.tsv ] && cp $K/CALLTARGET_OK.tsv $D/
python3 -I - $H $K/KIT.tsv > $D/SELF_SYMBOLS.tsv <<'P'
import sys
print('address\tsymbol'); s={}
for l in open(sys.argv[1]).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: s[q[0]]=q[2]
for l in open(sys.argv[2]).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5 and q[2]=='self': s[q[0]]=q[5]
for a in sorted(s): print(a,s[a],sep='\t')
P
c=LANEROOT/p9_b6/rd/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/calltargets.py
cd $W; python3 -I $c $D $D/o --root $W --exe /opt/fable_retail/Fable.exe | cut -c1-300 | tail -${3:-25}
