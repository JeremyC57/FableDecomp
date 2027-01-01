#!/bin/bash
# redo2.sh : tests, copies, homes and the builder inputs of C_ONE_LEFT3 (after redo1.sh)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; P=LEFT3; D=$N/w/$P; K=$S/keep/ED6; export NAMES1_FLAGS=$D/flags
rm -rf $D/rebuild/tests; python3 $K/e/tLEFT3.py
python3 -B testchk.py w/$P/rows w/$P/on/obj w/$P/tests.tsv w/$P 2>&1 | tail -3 | cut -c1-300; python3 -B copyhome.py w/$P w/$P/g2 w/$P/tab w/$P/tests.tsv 2>&1 | tail -4 | cut -c1-300
printf 'address\tfrom\tto\trule\n' > $D/hc0.tsv; python3 -B may.py $P $D/rows $D/on/src $D/oh/obj $D/on/obj $D/hc0.tsv $D/may.out | tail -1; grep '^HOME_CHANGE\|^TO_STRONG' $D/may.out
python3 -B $K/mkkit.py $P | cut -c1-400; [ -f $K/L3/model3.py ] && python3 $K/L3/model3.py; cd $W; git apply --check $S/lanes/ED2/kit_C_ONE_$P/edits.patch && echo patch applies
python3 $K/anondup.py $S/lanes/ED2/kit_C_ONE_$P/extra; echo REDO2 END
