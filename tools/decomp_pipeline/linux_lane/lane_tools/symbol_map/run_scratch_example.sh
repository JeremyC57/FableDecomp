#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
. $S/symmap_in/env.sh
D=$S/wt_census/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map
cd $S/codex_review/symbol_map
time bash $D/gen_map.sh out_d1bddab846 && echo MAP_DONE
