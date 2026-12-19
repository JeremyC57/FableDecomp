#!/bin/bash
# tryc.sh (CX1c): try.sh against proot_c (include tree = git archive of the tip + kit opt-ins), output under tryc/
# try.sh SRC ADDR LEN LEAFSUB [diff] : grade one source; print grade and number of differing instrs
source $S/p9_cx1/env.sh; export FABLE_ROOT=${CXROOT:-$S/p9_cx1/proot_c}
src=$(realpath $1) a=$2 n=$3 leaf=$4; w=$FABLE_P5_WORK/tryc/$(basename $src .cpp); rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
r=$(ROWLEN=$n timeout 300 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w 2>&1); echo "$r" > $w/out
g=$(echo "$r" | grep -m1 '^grade\|rror' | cut -c1-160)
nd=$(python3 $S/p9_cx1/tools/odiff.py $w/$a.obj $a "$leaf" 2>/dev/null > $w/diff; grep -c '^\*' $w/diff)
echo "$(basename $src) $g ndiff=$nd"; [ "$5" = diff ] && cat $w/diff
