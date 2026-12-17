#!/bin/bash
# reset.sh KIT : restore agent B's worktree to origin/FullDecomp (checked), then place $S/p4b/kits/KIT at its pending path
set -e -o pipefail
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_p4b12; cd $W
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out
git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
[ "$(git rev-parse HEAD)" = "$(git rev-parse origin/FullDecomp)" ] || { echo "RESET_FAIL"; exit 1; }
P=rebuild/candidates/manual/pending/2026-12-15_plan3/$1; mkdir -p $(dirname $P); rm -rf $P; cp -r $S/p4b/kits/$1 $P
echo "worktree at $(git rev-parse --short=10 HEAD)"
