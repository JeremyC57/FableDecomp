#!/bin/bash
# try.sh SRC ADDR [diff] : grade one source against proot (T + my include copy)
source /tmp/claude-0/s/998039617953/scratchpad/p9_lf3.env; export FABLE_ROOT=$S/p9_lf3/proot
src=$(realpath $1) a=$2; w=$FABLE_P5_WORK/try/$(basename $src .cpp); rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src)
r=$(timeout 900 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w 2>&1); echo "$r" > $w/out
echo "$(basename $src) $(echo "$r" | grep -m1 '^grade\|rror' | cut -c1-200)"
[ "$3" = diff ] && S=$S python3 $S/p9_lf3/tools/odiff.py $w/$a.obj $a "$leaf"
grep -E '^\s+(NEQ|MISSING)' $w/out | head -5
