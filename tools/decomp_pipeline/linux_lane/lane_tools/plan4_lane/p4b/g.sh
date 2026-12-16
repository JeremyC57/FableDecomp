#!/bin/bash
# g.sh TAG addr... : quick regrade (cwd = worktree); STRICT=1 adds strict headers/leaf
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export FABLE_ROOT=$PWD W=$PWD FABLE_REPO=$PWD PYTHONDONTWRITEBYTECODE=1 LANDVERIFY_WORK=$S/p4b/qm2/lv; LT=tools/decomp_pipeline/linux_lane/lane_tools
echo "FABLE_ROOT=$FABLE_ROOT" >&2; t=$1; shift; D=$S/p4b/qm2/rc_$t; rm -rf $D; mkdir -p $D; python3 $LT/recheck.py $D "$@" >/dev/null
if [ -n "$STRICT" ]; then export LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1; fi
python3 -u $LT/vland.py $D/payload.json $D/oracle.tsv --recheck-landed > $D/v.log 2>&1; grep -E '^[0-9a-f]{8} ' $D/v.log
