#!/bin/bash
# pret.sh KIT TREE: only the pre-check, in another lent worktree (clean and idle): the same steps as the pre part of gatet.sh. For a kit whose last pre-check log is one that stopped (ready.sh wants a PASS before gatet.sh starts).
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; T=${2:?}
cd $T || exit 1; export TREE=$T FABLE_ROOT=$T FABLE_REPO=$T; D=$T/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git log --oneline -1
cp $L/k/$N.README.md $KITS/$N/README.md; python3 $L/t/mirror.py $KITS/$N $D; bash $L/t/gate.sh pre $N; cp $L/$N.precheck.log $KITS/$N/logs/precheck.log
grep -q PRECHECK_PASS $L/$N.precheck.log || { echo "PRE STOP"; exit 1; }
