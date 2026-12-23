#!/bin/bash
# chainrun.sh <probe folder> <tree> <out> [step to go on from] [exe|tests|exetests]: chain.sh on a snapshot of this lane
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
export LP=$L/$1 FABLE_ROOT=$L/$2 OUT=$L/$3 WORK=$L/tw_$3 B=$L/before FROM=${4:-}; ARG=${5:-}
git -C $W fetch -q; P=rebuild/candidates/manual
for f in LINK_OPEN_NOW LINK_TABLES_OPEN A_INFLIGHT_NOW; do git -C $W show origin/FullDecomp:$P/naming/link_first/$f.tsv > $B/$f.tsv; done
git -C $W show origin/FullDecomp:$P/COORDINATION_CLAIMS.tsv > $B/CLAIMS.tsv
I=; for x in $S/p7_inflight/*.txt $B/A_INFLIGHT_NOW.tsv; do I="$I --inflight $x"; done
export BEFORE=$B/LINK_OPEN_NOW.tsv TABLES=$B/LINK_TABLES_OPEN.tsv SITES=$L/wb/WRONG_BODY.tsv
export REPORT="--kits $S/codex_review/kits$I --claims $B/CLAIMS.tsv --known $L/known.tsv"

date -u; bash $G/chain.sh $ARG; rc=$?; date -u; echo "chainrun.sh ended rc $rc"; exit $rc
