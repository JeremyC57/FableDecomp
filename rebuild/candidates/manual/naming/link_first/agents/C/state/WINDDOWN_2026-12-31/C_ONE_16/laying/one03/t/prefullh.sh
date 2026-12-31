#!/bin/bash
# prefullh.sh KIT: pre-check in headtree, and when it passes, the full gate in W; ends FULL END or PRE STOP
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; export TREE=$L/headtree W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree; cd $W; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
python3 $L/v12/one03/t/mirror.py $KITS/$N $D; bash $L/v12/one03/t/gate.sh pre $N; cp $L/$N.precheck.log $KITS/$N/logs/precheck.log; grep -q PRECHECK_PASS $L/$N.precheck.log || { echo "PRE STOP"; exit 1; }
git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include; rm -f ghidra_out/labels_kits_${N}_*.tsv; git rev-parse HEAD > $KITS/$N/logs/GATED_AT.txt; bash $L/v12/one03/t/fullh.sh $N
