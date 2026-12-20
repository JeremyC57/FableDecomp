#!/bin/bash
# release.sh PRODUCER KIT "addr addr ..." : append one plan6 P1.tsv line releasing parked rows to a link-first kit; checks parked + in-flight; commits from wt_coord and pushes.
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_coord; PR=$1; K=$2; A=$3
cd $W; [ -z "$(git status --porcelain)" ] || { echo "wt_coord dirty"; exit 1; }
git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD
Q=rebuild/candidates/manual/naming/plan6/queue/P1.tsv; PK=rebuild/candidates/manual/naming/plan5/assign/parked
src=""; for a in $A; do f=$(grep -li "$a" $PK/*.tsv | xargs -n1 basename | head -1); [ -n "$f" ] || { echo "NOT PARKED: $a"; exit 1; }; src="$src $f"
  own=$S/p7_inflight/$PR.txt; for x in $S/p7_inflight/*.txt; do [ "$x" = "$own" ] && continue; case $PR in LF5) [ "$x" = $S/p7_inflight/LF1.txt ] && continue;; LF6) [ "$x" = $S/p7_inflight/LF2.txt ] && continue;; CX1d) case $x in */CX1*.txt) continue;; esac;; esac; grep -qi "$a" $x && { echo "CLAIMED in $(basename $x): $a"; exit 1; }; done; done
files=$(echo $src | tr ' ' '\n' | sort -u | tr '\n' ' '); n=$(tail -1 $Q | cut -f1); n=$((n+1)); c=$(echo $A | wc -w)
printf '%s\taddr:LF-%s:%s\tD\t%s\t%s\t\tcoordinator %s: link-first %s may edit these %s parked rows (%s)\n' $n $PR ${K#*_} "$A" $c "$(date -u +%F)" $PR $c "${files% }" >> $Q
git add $Q; git commit -q -m "tools: release $c parked rows to the link-first $PR kit $K (plan6 queue line $n)" -m "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
for i in 1 2 3 4; do git push -q origin HEAD:FullDecomp && break; sleep $((i*5)); git fetch -q origin FullDecomp; git merge -q --no-edit -m "Merge origin/FullDecomp into the coordinator commit" FETCH_HEAD; done
git merge-base --is-ancestor HEAD origin/FullDecomp 2>/dev/null || git fetch -q origin FullDecomp; git log --oneline -1; echo "line $n"
