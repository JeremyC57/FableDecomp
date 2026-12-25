#!/bin/bash
# full.sh KIT: mirror the kit into W (clean) and run the full gate through gate_slot (after pre56.sh was clean)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd ${W:?} || exit 1; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N
[ -z "$(git status --porcelain | grep -v agents/C/kits)" ] || { echo "W not clean"; exit 1; }
python3 $L/t/mirror.py $KITS/$N $D; bash $L/t/gate.sh full $N; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log
bash $L/t/cleanlogs.sh $N; echo FULL END
