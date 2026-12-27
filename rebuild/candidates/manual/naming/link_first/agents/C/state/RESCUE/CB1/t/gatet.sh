#!/bin/bash
# gatet.sh KIT TREE: as gatew.sh, but in another lent worktree (clean and idle), so that W is free for a build. Same scripts and steps.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; T=${2:?}; cd $W; bash $L/t/ready.sh $N || { echo "NOT READY"; exit 1; }
cd $T || exit 1; export TREE=$T FABLE_ROOT=$T FABLE_REPO=$T; D=$T/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git log --oneline -1; git log --oneline origin/FullDecomp-C..HEAD | head -2
W=$T python3 $L/t/censusfull.py $L/pm/census_missing.txt || { echo "CENSUS NOT COMPLETE: no gate"; exit 1; }
cp $L/k/$N.README.md $KITS/$N/README.md; cp $L/$N.step56.log $KITS/$N/logs/step5_6b.log; cp $L/s56_$N/CALLTARGETS.txt $KITS/$N/logs/calltargets.log; cp $L/$N.usedcopies.log $KITS/$N/logs/usedcopies.log; cp $L/$N.kt.log $KITS/$N/logs/kit_tests.log
(cd $T; W=$T PYTHONPATH=$L/t python3 $L/t/fresh.py $N | tail -3); bash $L/t/stagesha.sh $N
python3 $L/t/mirror.py $KITS/$N $D; bash $L/t/gate.sh pre $N; cp $L/$N.precheck.log $KITS/$N/logs/precheck.log; grep -q PRECHECK_PASS $L/$N.precheck.log || { echo "PRE STOP"; exit 1; }
cd $T; git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include; rm -f ghidra_out/labels_kits_${N}_*.tsv; git rev-parse HEAD > $KITS/$N/logs/GATED_AT.txt
[ -z "$(git status --porcelain | grep -v agents/C/kits)" ] || { echo "tree not clean"; exit 1; }
python3 $L/t/mirror.py $KITS/$N $D; bash $L/t/gate.sh full $N; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log; bash $L/t/cleanlogs.sh $N; echo FULL END
