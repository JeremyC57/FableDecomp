#!/bin/bash
# ktree.sh KIT: $L/v12/one03/kt/KIT/{head,new}: rebuild/{src,include} + catalog of origin/FullDecomp-C; new = with k/KIT.patch (src and include) -- plain folders, no git worktree
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $W; T=$L/v12/one03/kt; H=$(git rev-parse --short=10 ${BASEREF:-origin/FullDecomp-C}); mkdir -p $T
if [ ! -d "$T/head_$H" ]; then while pgrep -f "CB1/t/ktrial.py" >/dev/null; do sleep 5; done; for o in $T/head_*; do [ -d "$o" ] && rm -rf "$o"; done; mkdir -p $T/head_$H; git archive ${BASEREF:-origin/FullDecomp-C} ghidra_out/coverage.tsv tools rebuild/oracles rebuild/src rebuild/include rebuild/build_candidates.ps1 | tar -x -C $T/head_$H; fi
rm -rf "${T:?}/$N"; cp -rl $T/head_$H $T/$N; cd $T/$N
# kits that land before this one (k/KIT/base.lst, in their order) are applied first, with their new headers
for K in $(cat $L/k/$N/base.lst 2>/dev/null) $N; do
grep -E "^\+\+\+ b/" $L/k/$K.patch | sed 's,+++ b/,,' | while read f; do [ -f "$f" ] && [ $(stat -c %h "$f") -gt 1 ] && { cp --remove-destination "$T/head_$H/$f" "$f"; }; done
patch -p1 -s --no-backup-if-mismatch < <(python3 - $L/k/$K.patch <<'P'
import re,sys
t=open(sys.argv[1],newline='',encoding='utf-8',errors='surrogateescape').read()
sys.stdout.reconfigure(encoding='utf-8',errors='surrogateescape',newline='')
sys.stdout.write(''.join(p for p in re.split(r'(?m)^(?=diff --git )',t) if ' b/rebuild/tests/' not in p.split('\n',1)[0]))
P
) || { echo PATCH_FAILED $K; exit 1; }
[ $K != $N ] && [ -f $L/k/$K/newhdr.txt ] && { set -- $(cat $L/k/$K/newhdr.txt); R=$1; shift; for h in "$@"; do mkdir -p $(dirname rebuild/include/$h); cp --remove-destination $R/$h rebuild/include/$h; done; }
done
echo "$T/head_$H $T/$N"
