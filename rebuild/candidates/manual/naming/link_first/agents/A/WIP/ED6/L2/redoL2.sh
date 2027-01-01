#!/bin/bash
# redo.sh PART : seeds -> stage -> objects, tables -> tests -> copies -> kit inputs
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; P=$1; D=$N/w/$P; K=$S/keep/ED6
export NAMES1_FLAGS=$D/flags; python3 $K/L2/texts2.py && python3 $K/L2/mk2.py || exit 1; bash $K/pre.sh $P 2>&1 | cut -c1-400; rm -f $D/grades.tsv; python3 -B chk.py w/$P @w/$P/rows 2>&1 | tail -1; awk '$2==2{print $1}' $D/grades.tsv | sort -u > $D/g2; cat $D/tab/OTHER.tsv | cut -c1-200
rm -rf $D/rebuild/tests; if [ ${P:0:2} = 06 ]; then T="$K/e/t${P#0?}*.py $K/e/t${P#??}.py"; else T="$K/e/t$P*.py"; fi; for t in $T; do [ -f $t ] && python3 $t; done
python3 -B testchk.py w/$P/rows w/$P/on/obj w/$P/tests.tsv w/$P 2>&1 | tail -3 | cut -c1-300; python3 -B copyhome.py w/$P w/$P/g2 w/$P/tab w/$P/tests.tsv 2>&1 | tail -4 | cut -c1-300
head -1 $D/hc0.tsv >/dev/null 2>&1 || printf 'address\tfrom\tto\trule\n' > $D/hc0.tsv; python3 -B may.py $P $D/rows $D/on/src $D/oh/obj $D/on/obj $D/hc0.tsv $D/may.out | tail -1; grep '^HOME_CHANGE\|^TO_STRONG' $D/may.out
python3 -B $K/mkkit.py $P | cut -c1-400; python3 $K/L2/model2.py; cd $W; git apply --check $S/lanes/ED2/kit_C_ONE_$P/edits.patch && echo patch applies; echo REDO END
python3 $S/keep/ED6/anondup.py $S/lanes/ED2/kit_C_ONE_$P/extra
