#!/bin/bash
# gate.sh pre|full KIT: run the kit's land_check from the worktree copy; log back into $KITS/KIT/logs
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
[ -n "$TREE" ] && export W=$TREE FABLE_ROOT=$TREE FABLE_REPO=$TREE GEN4_WT=$TREE LANDVERIFY_WORK=$L/lv_h; M=$1; N=$2; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N; cd $W
if [ $M = pre ]; then LAND_PRE=1 nice -n 10 bash $D/land_check.sh $L/run_pre_$N > $L/$N.precheck.log 2>&1; tail -1 $L/$N.precheck.log
else bash $S/gate_slot.sh nice -n 10 bash $D/land_check.sh $L/run_$N > $L/$N.land_check.log 2>&1; tail -1 $L/$N.land_check.log; fi
