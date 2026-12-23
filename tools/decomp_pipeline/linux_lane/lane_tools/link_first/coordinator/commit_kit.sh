#!/bin/bash
# commit_kit.sh KIT PENDING_DIR TAG "subject": copy a gated kit into the pending dir, commit, push, queue it.
# Refuses a kit with any file over 400 KB, total over 2 MB, scratch paths in README/sources, or a mid-landing / dirty / detached tree.
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; R=/home/user/FableDecomp
KIT=$1; D=$2; TAG=$3; SUBJ=$4; K=$S/codex_review/kits/$KIT
[ -d "$K" ] || { echo "no kit $K"; exit 1; }
big=$(find "$K" -type f -size +400k); [ -z "$big" ] || { echo "REFUSED: files over 400 KB:"; echo "$big"; exit 1; }
kb=$(du -sk --apparent-size "$K" | cut -f1); [ "$kb" -le 2048 ] || { echo "REFUSED: kit is ${kb} KB"; exit 1; }
[ -z "$(find "$K" -type d -name _work)" ] || { echo "REFUSED: _work folder in kit"; exit 1; }
! grep -rlq "/tmp/claude" "$K/README.md" "$K/stage" 2>/dev/null || { echo "REFUSED: scratch path in README or stage"; exit 1; }
cd $R
[ "$(git rev-parse --abbrev-ref HEAD)" = FullDecomp ] || { echo "REFUSED: main clone not on FullDecomp"; exit 1; }
[ -z "$(git status --porcelain)" ] || { echo "REFUSED: main clone dirty (landing in progress?)"; exit 1; }
pgrep -f "land_followon.sh|coordinator/kit/land_check.sh|/fin.sh" >/dev/null && { echo "REFUSED: a kit is landing"; exit 1; }
cp -r "$K" "$D/"
git add "$D/$KIT"
git commit -q -m "$SUBJ" -m "Co-Authored-By: Claude Code <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01BuaLu9xVTMM9F5GsEcYsw2"
git push -q origin FullDecomp
git log --oneline -1
git -C $S/wt_coord checkout -q --detach "$(git rev-parse HEAD)"
QK_DIR=$D QK_TAG=$TAG python3 $S/queue_kit.py "$KIT" | tail -1
