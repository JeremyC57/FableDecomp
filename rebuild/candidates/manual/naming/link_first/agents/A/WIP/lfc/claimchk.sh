#!/bin/bash
# claimchk.sh COMMIT : new claim lines of a commit against ED1/ED2 lists and saved edits (exact 8-digit addresses, header names)
cd $S/wt_coord; bash $S/lfc/sync.sh
git show $1 --format= -- rebuild/candidates/manual/COORDINATION_CLAIMS.tsv | grep '^+2026' | cut -c1-330
for b in $(git show $1 --format= -- rebuild/candidates/manual/COORDINATION_CLAIMS.tsv | grep '^+2026' | cut -f3 | tr ',' '\n'); do b=$(basename $b .h)
 grep -n "^$b" $S/p7_inflight/*.txt | sed "s#.*/#LIST #"
 grep -rl "$b" $S/keep/ED1 $S/keep/ED2 --include=rows.txt --include='*.patch' --include=HAND.tsv --include=edit.py --include=cand.txt --include=headers.py | grep -v ALLRS6 | sed "s#$S/keep/#EDIT $b #"; done; tail -1 $S/landq.log; date -u +%T
