#!/bin/bash
# pre.sh KIT : builder's pre-check (LAND_PRE=1: steps 0 to 3, 3b, 8) on the current HEAD of $W; the tree is reset afterwards
source LANEROOT/p9_b7/env2; [ -z "$TREE" ] || export W=$TREE FABLE_ROOT=$TREE; K=$1; G=$S/p9_b7/gate2; mkdir -p $G; cd $W
[ -z "$(git status --porcelain -- rebuild ghidra_out docs tools)" ] || { echo "worktree not clean: save edits first"; exit 3; }
P=$W/rebuild/candidates/manual/pending/2026-12-22_b7; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
LAND_PRE=1 nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/pre_$K > $G/pre_$K.log 2>&1; echo "rc=$?"; tail -4 $G/pre_$K.log | cut -c1-400
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
