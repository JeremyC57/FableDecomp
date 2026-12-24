#!/bin/bash
# xttest.sh NAME ROW...: behaviour tests (kit_tests.py) of the working text of tree xt, through a mock kit folder in sroot
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; shift; X=${X:-$L/xt}; K=$L/sroot/codex_review/kits/$N; rm -rf "${L:?}/sroot/codex_review/kits/$N"; mkdir -p $K/stage; cd $X
for f in $(git status --porcelain -uall | grep -v "^ D" | cut -c4-); do mkdir -p $K/stage/$(dirname $f); cp $f $K/stage/$f; done; echo "$@" | tr ' ' '\n' > $K/rows.txt; [ -s $L/out/$N/CATALOG_EDITS.tsv ] && cp $L/out/$N/CATALOG_EDITS.tsv $K/
export S=$L/sroot W=$X FABLE_ROOT=$X FABLE_REPO=$X; nice -n 10 python3 $X/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $N 2>&1 | tail -40
