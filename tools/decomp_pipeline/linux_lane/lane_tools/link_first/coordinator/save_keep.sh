#!/bin/bash
# save_keep.sh: commit a rescue copy of the agents' keep folders ($S/keep/<AGENT>) and claims to agents/A/WIP (owner, 2026-12-16: progress is pushed; container changes of 2026-12-19 and 2026-12-23)
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_coord; L=rebuild/candidates/manual/naming/link_first; D=$L/agents/A/WIP
cd $W; [ -z "$(git status --porcelain)" ] || { echo "REFUSED: wt_coord dirty"; exit 1; }
b=$(find $S/keep -type f \( -size +400k -o -iname '*.obj' -o -iname '*.exe' -o -iname '*.dll' -o -iname '*.lib' -o -iname '*.pdb' -o -iname '*.bin' -o -iname '*.zip' -o -iname '*.7z' -o -iname '*.pyc' \)); [ -z "$b" ] || { echo "REFUSED: not for the repo:"; echo "$b"; exit 1; }
b=$(grep -rlE 'drive\.google|drive\.usercontent' $S/keep || true); [ -z "$b" ] || { echo "REFUSED: download link in"; echo "$b"; exit 1; }
git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD || { echo "REFUSED: unpushed commits in wt_coord"; exit 1; }; git checkout -q --detach FETCH_HEAD
mkdir -p $D; for a in $(ls $S/keep); do [ -n "$(ls -A $S/keep/$a)" ] && { mkdir -p $D/$a; cp -r $S/keep/$a/. $D/$a/; }; done
{ printf 'address\tagent\n'; for f in $(ls $S/p7_inflight/*.txt | grep -v B_STRONG); do awk -v a=$(basename $f .txt) '/^[0-9a-f]{8}/{print $1"\t"a}' $f; done; } | sort -u -k1,1 > $L/A_INFLIGHT_NOW.tsv; sed -i '/^address\tagent$/d; 1i address\tagent' $L/A_INFLIGHT_NOW.tsv
git add $D $L/A_INFLIGHT_NOW.tsv; git diff --cached --quiet && { echo "nothing new"; exit 0; }
git commit -q -m "docs: rescue copy of the agents' tools and unfinished kits" -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
for i in 1 2 3 4; do git push -q origin HEAD:FullDecomp && break; sleep $((i*5)); git fetch -q origin FullDecomp; git merge -q --no-edit FETCH_HEAD; done; git log --oneline -1
