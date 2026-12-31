#!/bin/bash
# allchecks.sh KIT: kit tests, pre56 with step 6, local_models, thinof_kit; ends ALLCHECKS END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; H=${CHKTREE:-$L/headtree}; export W=$H FABLE_ROOT=$H FABLE_REPO=$H; cd $H; [ -z "$(git status --porcelain | grep -v '^??')" ] || { echo dirty; exit 1; }
nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $N > $L/$N.kt.log 2>&1; cp $L/$N.kt.log $KITS/$N/logs/kit_tests.log; tail -3 $L/$N.kt.log; git status --porcelain | head -3; git checkout -q -- .
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $KITS/$N; bash $S/lanes/CB2/tools/thinof_kit.sh $KITS/$N
bash $L/v12/one03/t/pre56.sh $N; grep "^step6\|STOP6\|same verdict\|better" $L/$N.step56.log; echo ALLCHECKS END
