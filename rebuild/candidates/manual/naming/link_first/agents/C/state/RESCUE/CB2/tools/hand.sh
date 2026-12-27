# hand.sh KIT D : after a build with 0 lines left: rows of r/KIT/hand (HANDOWN.in, DATA_ADDEND.tsv, src/, TABLE_ADD.tsv) are staged by the lane's handown.py (EXTRA_RULES "DATA_ADDEND rows in the build step"); called by bk.sh in W
K=$1; D=$2; H=$L/r/$K/hand; [ -f $H/HANDOWN.in ] || exit 0
T=$L/handtmp_$K; rm -rf "${T:?}"; mkdir -p $T; cp -r $H/. $T/; ln -s $D/$K/_work $T/_work
python3 $LT/link_first/agent_tools/CX1/handown.py $T $D/$K || { echo "HAND STOP"; exit 1; }
[ -f $H/TABLE_ADD.tsv ] && cat $H/TABLE_ADD.tsv >> $D/$K/TABLE_CHANGES.tsv
[ -f $H/EXPECTED_ADD.tsv ] && cat $H/EXPECTED_ADD.tsv >> $D/$K/EXPECTED_MOVES.tsv   # moves of the hand rows, which the builder does not predict (main, 2026-12-27, C_AISTATE_2)
(cd $W; python3 $L/tools/handobj.py $D/$K $D/$K) || { echo "HAND STOP objects"; exit 1; }
rm -rf "${T:?}"; echo "HAND OK $K"
