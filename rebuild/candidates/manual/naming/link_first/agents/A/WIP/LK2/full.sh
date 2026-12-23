#!/bin/bash
# full.sh: after snap.sh, the chain on the whole snapshot. $1: name of a step to go on from
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
until grep -q "FAILED\|ended rc" $L/snap2.log; do sleep 10; done
grep -q "ended rc 0" $L/snap2.log || { echo "full.sh FAILED: the snapshot did not end well"; exit 1; }
export LP=$L/lp1 FABLE_ROOT=$L/root OUT=$L/out1 WORK=$L/tw1 B=$L/before FROM=${1:-}
git -C $W fetch -q; P=rebuild/candidates/manual
for f in LINK_OPEN_NOW LINK_TABLES_OPEN A_INFLIGHT_NOW; do git -C $W show origin/FullDecomp:$P/naming/link_first/$f.tsv > $B/$f.tsv; done
git -C $W show origin/FullDecomp:$P/COORDINATION_CLAIMS.tsv > $B/CLAIMS.tsv
I=; for x in $S/p7_inflight/*.txt $B/A_INFLIGHT_NOW.tsv; do I="$I --inflight $x"; done
export BEFORE=$B/LINK_OPEN_NOW.tsv TABLES=$B/LINK_TABLES_OPEN.tsv SITES=$L/wb/WRONG_BODY.tsv
export REPORT="--kits $S/codex_review/kits$I --claims $B/CLAIMS.tsv --known $L/known.tsv"
date -u; bash $G/chain.sh; rc=$?; date -u; echo "full.sh ended rc $rc"
