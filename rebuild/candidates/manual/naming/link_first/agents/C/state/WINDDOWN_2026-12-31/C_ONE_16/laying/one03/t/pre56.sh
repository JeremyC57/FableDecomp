#!/bin/bash
# pre56.sh KIT: in headtree: pre-check, then step56.py on the applied tree; headtree is cleaned afterwards
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; H=${CHKTREE:-$L/headtree}; D=$H/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N; 
exec 9>"$L/lock.$(basename $H)"; flock -n 9 || { echo "PRE56 LOCKED: another check run works in $H"; exit 9; }
export TREE=$H; cd $H; git checkout -q -- .; python3 $L/v12/one03/t/mirror.py $KITS/$N $D || exit 1; bash $L/v12/one03/t/gate.sh pre $N; cp $L/$N.precheck.log $KITS/$N/logs/precheck.log
export W=$H FABLE_ROOT=$H FABLE_REPO=$H; cd $H; rm -rf "${L:?}/s56_$N"; nice -n 10 bash $L/v12/one03/t/step4.sh $N $L/s56_$N > $L/$N.step56.log 2>&1; nice -n 10 python3 $L/v12/one03/t/step56.py $N >> $L/$N.step56.log 2>&1; nice -n 10 bash $L/v12/one03/t/step6.sh $N $L/s56_$N >> $L/$N.step56.log 2>&1; echo "usedcopies:" >> $L/$N.step56.log; O=$L/s56_$N/lv; python3 $L/v12/one03/t/usedcopies.py --all ${O:-none} $KITS/$N/rows.txt > $L/$N.usedcopies.log 2>&1; echo "usedcopies exit $?" >> $L/$N.step56.log; cat $L/$N.usedcopies.log >> $L/$N.step56.log; grep "STOP\|exit\|regrade\|summary" $L/$N.step56.log | cut -c1-250; echo PRE56 END
git checkout -q -- .; git clean -fdq rebuild ghidra_out; rm -f ghidra_out/labels_kits_${N}_*.tsv; git status --porcelain | grep -v agents/C/kits
