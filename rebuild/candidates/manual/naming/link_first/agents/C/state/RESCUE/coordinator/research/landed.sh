#!/bin/bash
# landed.sh "NOTE" : checks every kit landq.log calls landed since the last run (commit on origin, gate line, rows on the branch), sets SHIPPED.tsv, writes one log entry, pushes
S=/tmp/claude-0/s/912842151751/scratchpad; cd $S/wt_coord; A=rebuild/candidates/manual/naming/link_first/agents/C; P=$S/research/landed.pos; [ -s $P ] || echo 2 > $P   # C_RES_1 and E1_CALLS_2 are logged
git fetch -q origin FullDecomp-C; git merge -q --ff-only FETCH_HEAD >/dev/null 2>&1
mapfile -t N < <(grep " landed " $S/landq.log | tail -n +$(( $(cat $P) + 1 ))); [ ${#N[@]} = 0 ] && { echo "nothing new"; exit 0; }
T=""; for l in "${N[@]}"; do set -- $l; k=$2; c=$4
  git merge-base --is-ancestor $c origin/FullDecomp-C || { echo "STOP $k $c not on origin"; exit 1; }
  g=$(ls $S/land_*_$k.log | head -1); grep -q "KIT_${k}_GATES_PASS" $g || { echo "STOP $k no gate line in $g"; exit 1; }
  s=$(git log -1 --format=%s $c); n=$(git show --name-only --format= $c -- rebuild/src/compiled | grep -c cpp)
  python3 - $A/SHIPPED.tsv $k $c <<'P'
import sys
p,k,c=sys.argv[1:]; L=open(p).read().splitlines(); hit=[i for i,l in enumerate(L) if l.split('\t')[0]==k]
if hit: a=L[hit[-1]].split('\t'); a[2]='landed '+c; L[hit[-1]]='\t'.join(a)
elif k.startswith('C_'): L.append(k+'\t-\tlanded '+c)
open(p,'w').write('\n'.join(L)+'\n')
P
  T="$T- $c $s; gate PASS, $n sources changed"$'\n'; done
{ echo; echo "## 2026-12-24 C: landings of the queue at C ($(date -u +%H:%M) UTC) (C->A)"; echo "C->A: landed on FullDecomp-C:"; printf '%s' "$T"; [ -n "$1" ] && echo "C->A: $1"; } >> docs/journal/2026-11/COORDINATION_LOG.md
bash $S/research/cpush.sh "docs: C logs ${#N[@]} landing(s) of the queue" 2>&1 | tail -1 | tail -c 150; grep -c " landed " $S/landq.log > $P; printf '%s' "$T" | cut -c1-200
