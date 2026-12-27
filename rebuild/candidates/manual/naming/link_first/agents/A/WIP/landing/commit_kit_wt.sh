#!/bin/bash
# commit_kit_wt.sh KIT PENDING_DIR TAG "subject": like commit_kit.sh, but commits from wt_coord on top of origin/FullDecomp,
# so it works while the landing queue is busy in the main clone (the runner fetches+merges a kit folder it cannot find).
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_coord
KIT=$1; D=$2; TAG=$3; SUBJ=$4; K=$S/codex_review/kits/$KIT
[ -d "$K" ] || { echo "no kit $K"; exit 1; }
big=$(find "$K" -type f -size +400k); [ -z "$big" ] || { echo "REFUSED: files over 400 KB:"; echo "$big"; exit 1; }
# 2 MB of text NEW to the repository per kit. (2026-12-26, C_PKTABLES_2) A kit of C stands in agents/C/kits already; a file whose content origin/FullDecomp has
# costs nothing a second time, so only the other files count. The limit itself and the 400 KB per file are unchanged.
kb=$(du -sk --apparent-size "$K" | cut -f1)
if [ "$kb" -gt 2048 ]; then git -C $W fetch -q origin FullDecomp; T=$(mktemp -d); git -C $W ls-tree -r FETCH_HEAD | awk '{print $3}' | sort -u > $T/b
  [ -s $T/b ] || { echo "REFUSED: could not list the repository's files"; exit 1; }
  find "$K" -type f -printf '%s %p\n' > $T/f; cut -d' ' -f2- $T/f | git -C $W hash-object --no-filters --stdin-paths > $T/h; [ "$(wc -l < $T/h)" = "$(wc -l < $T/f)" ] || { echo "REFUSED: could not read every file of the kit"; exit 1; }
  nb=$(paste -d' ' $T/h $T/f | awk 'NR==FNR{h[$1]=1;next} !($1 in h){s+=$2} END{printf "%d",(s+1023)/1024}' $T/b -); rm -r -- "$T"
  [ "$nb" -le 2048 ] || { echo "REFUSED: kit is ${kb} KB, ${nb} KB of it new to the repository"; exit 1; }; echo "kit is ${kb} KB, ${nb} KB of it new to the repository"; fi
[ -z "$(find "$K" -type d -name _work)" ] || { echo "REFUSED: _work folder in kit"; exit 1; }
! grep -rlq "/tmp/claude" "$K/README.md" "$K/stage" 2>/dev/null || { echo "REFUSED: scratch path in README or stage"; exit 1; }
cd $W; [ -z "$(git status --porcelain)" ] || { echo "REFUSED: wt_coord dirty"; exit 1; }
git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD || { echo "REFUSED: wt_coord has commits not on origin/FullDecomp; push them first"; exit 1; }
git checkout -q --detach FETCH_HEAD
[ ! -e "$D/$KIT" ] || { echo "REFUSED: $D/$KIT already exists"; exit 1; }
mkdir -p "$D"; cp -r "$K" "$D/"; git add "$D/$KIT"
git commit -q -m "$SUBJ" -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
for i in 1 2 3 4; do git push -q origin HEAD:FullDecomp && break; sleep $((i*5)); git fetch -q origin FullDecomp; git merge -q --no-edit FETCH_HEAD; done
git log --oneline -1
QK_DIR=$D QK_TAG=$TAG python3 $S/queue_kit.py "$KIT" 2>&1 | tail -1
