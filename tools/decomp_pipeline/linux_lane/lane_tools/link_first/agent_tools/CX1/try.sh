#!/bin/bash
# try.sh SRC ADDR LEN LEAFSUB [diff] : grade one source; print grade and number of differing instrs
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; export FABLE_ROOT=${PROOT:-$S/wt_cx1}
src=$(realpath $1) a=$2 n=$3 leaf=$4; w=$FABLE_P5_WORK/try/$(basename $src .cpp); rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
r=$(ROWLEN=$n timeout 300 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w 2>&1); echo "$r" > $w/out
g=$(echo "$r" | grep -m1 '^grade\|rror' | cut -c1-160)
nd=$(python3 $S/p9_cx1/tools/odiff.py $w/$a.obj $a "$leaf" 2>/dev/null > $w/diff; grep -c '^\*' $w/diff)
echo "$(basename $src) $g ndiff=$nd"; [ "$5" = diff ] && cat $w/diff
