#!/bin/bash
# ce.sh KIT : the kit's CATALOG_EDITS.tsv into the worktree's catalog, for the checks that run with the kit's texts in the tree (after keep/ED7/ce.sh); restore.sh takes it back
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; T=$S/wt_ed2; L=$S/lanes/ED2; f=$L/kit_$1/CATALOG_EDITS.tsv; [ -s "$f" ] || exit 0
mkdir -p $L/w_ce; cp $f $L/w_ce/CATALOG_EDITS.tsv; python3 $T/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/catalog_edits.py $L/w_ce $T
