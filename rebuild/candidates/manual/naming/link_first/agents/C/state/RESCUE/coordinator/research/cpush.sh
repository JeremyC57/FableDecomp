#!/bin/bash
# cpush.sh "subject" ["body"] : commit all of wt_coord on FullDecomp-C and push; the queue owns the main checkout (A's rule: logs and kits come from wt_coord)
set -e; cd /tmp/claude-0/s/912842151751/scratchpad/wt_coord; if [ -e "$(git rev-parse --git-path MERGE_HEAD)" ]; then echo "REFUSED: a merge is open, resolve it first"; exit 1; fi; git add -A; git diff --cached --quiet && { echo nothing; exit 0; }
bad=$(git diff --cached --name-only | grep -vE '^(rebuild/candidates/manual/|docs/|tools/)' || true); [ -z "$bad" ] || { echo "REFUSED $bad"; exit 1; }
git commit -q -m "$1" ${2:+-m "$2"} -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo"
for i in 1 2 3 4 5; do git fetch -q origin FullDecomp-C; git merge -q --no-edit FETCH_HEAD; git push -q origin HEAD:FullDecomp-C && break; sleep $((i*5)); done
git fetch -q origin FullDecomp-C; git merge-base --is-ancestor HEAD origin/FullDecomp-C && git log --oneline -1
