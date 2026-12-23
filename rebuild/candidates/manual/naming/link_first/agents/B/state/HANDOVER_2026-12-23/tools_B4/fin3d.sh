#!/bin/bash
# fin3d.sh KDIR KIT [pre] : step 3d and the gate in wt_b4 for a kit whose other checks passed in the second lane (sr/orph.sh accepts wt_b4 only); pre: the pre-check and 7b again first
cd LANEROOT/p9_b4; unset B4_W B4_LOCK; exec 9>LANEROOT/p9_b4/wtree.lock; flock 9
source LANEROOT/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; export B4_GONE=$D/GONE.tsv
[ ! -f $D/HOLD ] || { echo "FIN_STOP HOLD"; exit 1; }
if [ "$3" = pre ]; then bash $T/pre.sh $2 6 > $D/pre2.log 2>&1; tail -6 $D/pre2.log | cut -c1-200; grep -q "KIT_$2_PRECHECK_PASS" $D/pre2.log || { echo "FIN_STOP precheck"; exit 1; }
 python3 $S/sr/precheck_7b.py $S/p9_b4/pf/$2/sdo $S/codex_review/kits/$2 > $D/pre7b.log 2>&1 || { tail -3 $D/pre7b.log; echo "FIN_STOP 7b"; exit 1; }; tail -1 $D/pre7b.log; fi
grep -q "POST_DONE $2" $D/post.log && grep -q "0 clashes, 0 gained" $D/pre7b.log || { echo "FIN_STOP $2 checks not complete"; exit 1; }
bash $T/orph.sh $2 > $D/orph.log 2>&1; tail -3 $D/orph.log | cut -c1-300; grep -q ORPH_PASS $D/orph.log || { echo "FIN_STOP 3d"; exit 1; }
bash $T/gate.sh $2 > $D/gate.out 2>&1; tail -4 $D/gate.out | cut -c1-300; echo FIN_DONE $2
