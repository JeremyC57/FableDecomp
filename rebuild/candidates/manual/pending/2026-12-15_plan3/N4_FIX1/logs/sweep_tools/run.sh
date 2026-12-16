#!/bin/bash
# resumable: orphan_check caches each row's symbol list in $S/orphan_cache, so a rerun is warm
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null; export FABLE_ROOT=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_tools1 W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_tools1 ORPHAN_JOBS=2
echo FABLE_ROOT=$FABLE_ROOT; cd $FABLE_ROOT; git log -1 --format=%h
nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/tools1/pre3d/oc /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/tools1/pre3d/oc /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/tools1/pre3d/hs.tsv /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/tools1/pre3d/hb.tsv
echo EXIT $?
