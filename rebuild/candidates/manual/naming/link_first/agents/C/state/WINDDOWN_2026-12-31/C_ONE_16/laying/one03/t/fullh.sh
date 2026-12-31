#!/bin/bash
# fullh.sh KIT: full gate in headtree (clean, pre-check there has passed on the same commit); ends FULL END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; H=$L/headtree; cd $H || exit 1; D=$H/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
exec 9>"$L/lock.headtree"; flock -n 9 || { echo LOCKED; exit 9; }
[ -z "$(git status --porcelain | grep -v agents/C/kits)" ] || { echo "headtree not clean"; exit 1; }
grep -q PRECHECK_PASS $L/$N.precheck.log || { echo "no pre-check"; exit 1; }
python3 $L/v12/one03/t/mirror.py $KITS/$N $D; git rev-parse HEAD > $KITS/$N/logs/GATED_AT.txt; TREE=$H bash $L/v12/one03/t/gate.sh full $N; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log
bash $L/v12/one03/t/cleanlogs.sh $N; echo FULL END
