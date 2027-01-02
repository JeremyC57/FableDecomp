#!/bin/bash
# nr.sh KIT : the kit's NEW_ROWS.tsv into the worktree's catalog, manifest and candidates list (the gate's own apply_new_rows.py, step 2), for the checks that run with the kit's texts in the tree; restore.sh takes it back
n=$KITS/$1/NEW_ROWS.tsv; [ -s "$n" ] && [ $(wc -l < $n) -gt 1 ] || exit 0; cd "$W" && python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/apply_new_rows.py $n
