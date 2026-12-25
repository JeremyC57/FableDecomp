#!/bin/bash
# preful.sh KIT: pre-check, then a clean tree, then the full gate at once
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; K=$KITS/$N; cd ${W:?} || exit 1; D=rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
[ -n "$SKIPPRE" ] || true; python3 $L/t/mirror.py $K $W/$D; clean() { git checkout -q -- .; rm -f ghidra_out/labels_kits_${N}_*.tsv; git status --porcelain; }
bash $L/t/gate.sh pre $N | grep PRECHECK_PASS || { echo PRE_STOP; exit 1; }
cp $L/$N.precheck.log $K/logs/precheck.log; cp $K/logs/precheck.log $D/logs/; clean
bash $L/t/gate.sh full $N; cp $L/$N.land_check.log $K/logs/land_check.log
