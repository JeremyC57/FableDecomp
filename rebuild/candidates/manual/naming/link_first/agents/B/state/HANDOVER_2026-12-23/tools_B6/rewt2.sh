#!/bin/bash
# rewt2.sh kNN BASE : put wt2 back to the state after kNN's build (base commit + edits_after.patch + catalog edits), for chain_rest.sh when another chain has reset the tree
source LANEROOT/p9_b6/env2; cd $W || exit 1; K=$S/p9_b6/$1
[ "$(git remote get-url --push origin)" = no_push ] || { echo "STOP push address"; exit 1; }
git update-index --no-assume-unchanged rebuild/build_candidates.ps1; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs; git checkout -q --detach $2 || exit 1
git update-ref refs/remotes/origin/FullDecomp HEAD; git apply $K/edits_after.patch || { echo "STOP apply"; exit 1; }
[ -f $K/CATEDITS.tsv ] && { python3 $S/p9_b6/tools/catapply.py $K/CATEDITS.tsv || exit 2; git update-index --assume-unchanged rebuild/build_candidates.ps1; }
echo "wt2 = $(git log -1 --format=%h) + $1's edits, $(git status --short | grep -v '^??' | wc -l) files changed"
