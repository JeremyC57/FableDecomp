#!/bin/bash
# kchain.sh KIT ROWS TAG [rl] : build + hpcheck + gate under PB1's tree lock; logs p9_pb1/b_TAG.log c_TAG.log. rl: tracker mismatch allowed (RELABEL kits)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$1 N=$2 T=$3 RL=$4; D=$S/p9_pb1
bash $D/tools/lock.sh bash $D/tools/build_kits.sh $K > $D/b_$T.log 2>&1
python3 $D/tools/hpcheck.py $K | tee $D/hp_$T.txt >> $D/b_$T.log
grep -q "rows $N .* OK" $D/hp_$T.txt || { echo HPCHECK_OR_ROWS_BAD >> $D/b_$T.log; exit 1; }
grep -qE "[1-9][0-9]* lines left" $D/b_$T.log && { echo LEFT_LINES_STOP >> $D/b_$T.log; exit 1; }
if ! grep -q "tracker check: matches" $D/b_$T.log; then [ "$RL" = rl ] && echo TRACKER_MISMATCH_RELABEL_EXPECTED >> $D/b_$T.log || { echo TRACKER_MISMATCH_STOP >> $D/b_$T.log; exit 1; }; fi
bash $D/tools/lock.sh bash $D/tools/gate_kits.sh $K > $D/c_$T.log 2>&1
python3 $D/tools/hpcheck.py $K >> $D/c_$T.log
echo CHAIN_DONE >> $D/c_$T.log
