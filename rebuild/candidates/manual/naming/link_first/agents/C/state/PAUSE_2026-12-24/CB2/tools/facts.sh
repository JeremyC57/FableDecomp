#!/bin/bash
# facts.sh KIT : numbers for the README of a built kit (run while W is free or idle; reads objects of w_KIT)
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; O=$L/w_$K/$K/_work/obj
echo "base: $(grep '^== ' $L/bk_$K.out | tail -1)"; tail -1 $L/$K.build.log; tail -1 $KITS/$K/logs/kit_tests.log; grep -a "^PRE6" $L/bk_$K.out
echo "== now NEQ"; bash $L/tools/pkrow.sh $K | cut -c1-300
echo "== head NEQ"; cut -f1 $L/rename_$K 2>/dev/null; cut -f1 $KITS/$K/logs/HAND.tsv | sed 1d | sort -u | while read a; do [ -f $O/$a.head.obj ] || continue; lf=$(git show HEAD:rebuild/oracles/self_symbols.tsv | grep "^$a" | cut -f2); [ -n "$lf" ] || lf=$(awk -F'\t' -v a=$a '$1==a&&$4==a{print $2}' $KITS/$K/logs/HAND.tsv | head -1); python3 -I -B $LT/pk_all/pk_all.py $O/$a.head.obj $a --leaf="$lf" --tsv --nohome=rebuild/oracles/nohome_copies.tsv 2>/dev/null | awk -F'\t' -v a=$a '$2=="NEQ"{print a,"home",$3,"bytes",$6,"home bytes",$7,"used",$8 $9,$5,$10}'; done | cut -c1-300
echo "== tables"; bash $L/tools/vtkit.sh $K $O; python3 $L/tools/vtcount.py $K $O | tail -3
echo "== outside"; grep -v "IDENTICAL\|identical" $L/run_$K/OUTSIDE_COPIES.txt 2>/dev/null | cut -c1-260 | head -40; echo "== sigs"; bash $L/tools/sigchk.sh $K | tail -8 | cut -c1-250; echo "== models"; python3 $LT/coordinator/kit/local_models.py $KITS/$K 2>&1 | tail -6 | cut -c1-250; python3 $L/tools/samefile.py $KITS/$K | tail -5 | cut -c1-200
