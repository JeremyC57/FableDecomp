# newdiff.sh KIT: the kit's stage rows compiled from the stage with FABLE_HDR_OVERLAY over wt_cb3 (which stands at the CURRENT head; the kit need not be applied), then research/gs/uc_count.py --all: every copy, used or not, against Fable.exe
# output $L/KIT.nd.txt (all differing copies), and those that HEAD's object of the row does not have with the same text (NEWDIFF)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; export S L FABLE_EXE; K=$1; O=$L/nd/$K; mkdir -p $O/n $O/h; H=$(git rev-parse HEAD); cd $W
cat > $O/one.sh <<'X'
r=$1; f=$2; t=$3; o=$4; python3 -I $LT/c32x/fx/cc.py $f $o $(python3 - $r <<'P'
import sys,os; sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP; print(' '.join(f for f in (CP.catalog('.')[sys.argv[1]].get('CompilerFlags') or '').split() if f not in ('/O2','/Oy','/W3')))
P
) > $o.log 2>&1; [ -f $o ] || echo "$r $t no object"
X
(cd $KITS/$K/stage; find rebuild/src -name "*.cpp") | while read f; do r=${f: -12:8}; echo "$r $KITS/$K/stage/$f n $O/n/$r.obj"; done > $O/list
export FABLE_HDR_OVERLAY=$KITS/$K/stage/rebuild/include
rm -f $O/n/*; nice -n 8 xargs -a $O/list -P 3 -L 1 bash $O/one.sh; unset FABLE_HDR_OVERLAY
cut -d" " -f1 $O/list > $O/rows; bash $L/tools/newdiff2.sh $K
