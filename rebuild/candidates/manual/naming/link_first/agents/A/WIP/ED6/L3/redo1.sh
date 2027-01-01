#!/bin/bash
# redo1.sh : texts, names, objects (one compile at a time), leaf lines, tables and grades of C_ONE_LEFT3
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; P=LEFT3; D=$N/w/$P; K=$S/keep/ED6; export NAMES1_FLAGS=$D/flags
python3 $K/L3/texts3.py && python3 $K/L3/mk3.py || exit 1; bash $K/L3/pre3.sh $P 2>&1 | cut -c1-400; rm -f $D/grades.tsv; python3 -B chk.py w/$P @w/$P/rows 2>&1 | tail -1; awk '$2==2{print $1}' $D/grades.tsv | sort -u > $D/g2; cat $D/tab/OTHER.tsv | cut -c1-200; rm -f $D/rebuild/src/compiled/01/21/global_Unwind01215020_01215020.cpp   # the leaf step gives it a Leaf line; only its test changes
echo REDO1 END
