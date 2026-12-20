#!/bin/bash
# try.sh SRC ADDR [diff] : grade one source against p9_lf16/proot; passes the row's `// Flags:` line to one.py (LF8 note: the LF7 try.sh ignored it)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf10_3.env; export FABLE_ROOT=$S/p9_lf16/proot
src=$(realpath $1) a=$2; w=$S/p9_lf16/try/$(basename $src .cpp); rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src); fl=$(grep -m1 -oP '^//\s*Flags:\s*\K.*' $src)
r=$(timeout ${TRY_TIMEOUT:-900} nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w $fl 2>&1); echo "$r" > $w/out
echo "$(basename $src) $(echo "$r" | grep -m1 '^grade\|rror' | cut -c1-200)"
[ "$3" = diff ] && S=$S python3 $S/p9_lf15/tools/odiff.py $w/$a.obj $a "$leaf"
grep -E '^\s+(NEQ|MISSING)' $w/out | head -5
