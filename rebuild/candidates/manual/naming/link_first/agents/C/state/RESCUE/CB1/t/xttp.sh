#!/bin/bash
# xttp.sh TREE PATCH NAME ROW...: behaviour tests of the texts that PATCH names, taken from TREE (a tree without git)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$1; P=$2; N=$3; shift 3; K=$L/sroot/codex_review/kits/$N; rm -rf "${L:?}/sroot/codex_review/kits/$N"; mkdir -p $K/stage; cd $X
for f in $(grep "^diff --git" $P | sed 's/.* b\///'); do mkdir -p $K/stage/$(dirname $f); cp $f $K/stage/$f; done; echo "$@" | tr ' ' '\n' > $K/rows.txt; [ -s $L/out/$N/CATALOG_EDITS.tsv ] && cp $L/out/$N/CATALOG_EDITS.tsv $K/
export S=$L/sroot W=$X FABLE_ROOT=$X FABLE_REPO=$X; nice -n 10 python3 $X/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $N 2>&1 | tail -100
