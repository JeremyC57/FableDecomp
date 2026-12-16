#!/bin/bash
# commit.sh KIT "subject" : commit only the kit folder from agent B's worktree on a fresh origin/FullDecomp, push (merge on reject, up to 4 tries)
set -o pipefail
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_p4b3; P=rebuild/candidates/manual/pending/2026-12-15_plan3/$1
cd $W; git reset -q --hard; git clean -fdq -- rebuild ghidra_out tools
git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
rm -rf $P; mkdir -p $(dirname $P); cp -r $S/p4b/kits/$1 $P; find $P -name __pycache__ -prune -exec rm -rf {} +
big=$(find $P -size +400k); [ -n "$big" ] && { echo "OVERSIDE $big"; exit 1; }
git add -- $P && git commit -q -m "$2

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu" -- $P || exit 1
for i in 1 2 3 4; do
  if git push -q origin HEAD:FullDecomp; then git log --oneline -1; exit 0; fi
  git fetch -q origin FullDecomp && git merge -q --no-edit origin/FullDecomp || exit 1
done
echo PUSH_FAILED; exit 1
