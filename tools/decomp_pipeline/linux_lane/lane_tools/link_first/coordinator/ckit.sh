#!/bin/bash
# ckit.sh LANE KIT ["subject"] : (coordinator, main session only) copy $S/LANE/kits/KIT into wt_coord at
# pending/2026-12-15_plan3/KIT on a fresh origin/FullDecomp, commit only that folder, push (merge on reject, 4 tries),
# then queue it with queue_kit.py. Subject defaults to "docs: kit KIT (PLAN5) handed back by agent LANE". Never amends/rebases/forces.
set -o pipefail
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_coord; L=$1; K=$2
P=rebuild/candidates/manual/pending/2026-12-15_plan3/$K; SRC=$S/$L/kits/$K
SUBJ=${3:-"docs: PLAN5 kit $K, gated by agent lane $L, ready for the landing queue"}
TR="Co-Authored-By: Claude Code <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01BuaLu9xVTMM9F5GsEcYsw2"
[ -f $SRC/README.md ] || { echo "no kit $SRC"; exit 1; }
for lg in $SRC/logs/*.log; do tail -2 $lg; done | grep "KIT_${K}_GATES_PASS" >/dev/null || { echo "gate log not PASS"; exit 1; }
cd $W || exit 1
git diff --quiet && git diff --cached --quiet || { echo "wt_coord dirty (tracked)"; exit 1; }
git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 1
[ -e $P ] && { echo "already in repo: $P"; exit 1; }
mkdir -p $(dirname $P); cp -r $SRC $P; find $P -name __pycache__ -prune -exec rm -rf {} +
big=$(find $P -size +400k); [ -n "$big" ] && { echo "OVERSIZE $big"; rm -rf $P; exit 1; }
bad=$(find $P -iname '*.obj' -o -iname '*.exe' -o -iname '*.pdb' -o -iname '*.dll'); [ -n "$bad" ] && { echo "BINARY $bad"; rm -rf $P; exit 1; }
git add -- $P && git commit -q -m "$SUBJ" -m "$TR" -- $P || exit 1
for i in 1 2 3 4; do
  if git push -q origin HEAD:FullDecomp; then git log --oneline -1; break; fi
  [ $i = 4 ] && { echo PUSH_FAILED; exit 1; }
  sleep $((i*3)); git fetch -q origin FullDecomp && git merge -q --no-edit -m "Merge origin/FullDecomp into coordinator commit of $K" -m "$TR" FETCH_HEAD || exit 1
done
python3 $S/queue_kit.py $K
