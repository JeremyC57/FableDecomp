#!/bin/bash
# reship.sh KIT PENDING_DIR TAG: put a set-aside kit back in the queue after its files in $S/codex_review/kits/KIT were corrected. Its queue lines in
# landq.txt and landq.aside must be gone first. Copies the kit over its committed folder, commits, pushes, queues it. (Rewritten 2026-12-23, container change.)
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_coord; KIT=$1; D=$2; TAG=$3; K=$S/codex_review/kits/$KIT
[ -d "$K" ] && [ -n "$TAG" ] || { echo "usage: reship.sh KIT PENDING_DIR TAG"; exit 1; }
! cut -f1 $S/landq.txt $S/landq.aside $S/landq.done | grep -qx "$KIT" || { echo "REFUSED: $KIT still has a line in landq.txt, landq.aside or landq.done"; exit 1; }
cd $W; [ -z "$(git status --porcelain)" ] || { echo "REFUSED: wt_coord dirty"; exit 1; }
git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD || { echo "REFUSED: wt_coord has unpushed commits"; exit 1; }; git checkout -q --detach FETCH_HEAD
[ -d "$D/$KIT" ] || { echo "REFUSED: no $D/$KIT on origin (use ship.sh)"; exit 1; }
# (2026-12-23) files that left the kit have to leave the committed folder too, else the landing applies them; ONE_GATE is ship.sh's own mark
( cd "$D/$KIT"; find . -type f ) | while read -r f; do [ -e "$K/$f" ] || [ "$f" = ./ONE_GATE ] || { echo "  gone from the kit: $f"; git rm -q -- "$D/$KIT/$f"; }; done
cp -r "$K/." "$D/$KIT/"; git add "$D/$KIT"
git diff --cached --quiet || git commit -q -m "land: requeue $KIT after a correction" -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
for i in 1 2 3 4; do git push -q origin HEAD:FullDecomp && break; sleep $((i*5)); git fetch -q origin FullDecomp; git merge -q --no-edit FETCH_HEAD; done
git log --oneline -1; QK_PLAN=LF QK_DIR=$D QK_TAG=$TAG python3 $S/queue_kit.py "$KIT" | tail -1
