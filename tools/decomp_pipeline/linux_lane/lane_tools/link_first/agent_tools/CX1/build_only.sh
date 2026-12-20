#!/bin/bash
# build_only.sh KIT... (CX1d): run_kits.sh without the gate: build, reserved.py --kit, move acceptance, finish (README). Gate later with regate.sh / gate_only.sh.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/p9_cx1/env.sh; export FABLE_TOOLS_REPO=$T; cd $S/p9_cx1
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== $KIT $(date +%T)"
  nice -n 10 bash $FABLE_GATE_SLOT bash tools/mk_cx1.sh $KIT $KD > $KD/build.log 2>&1
  grep -E "^build:|^prep:|^--headers|hdr.patch|BUILD_END|BASE=" $KD/build.log
  O=$FABLE_KITS_OUT/$KIT; [ -f $O/RENAME.tsv ] || { echo "BUILD_FAILED $KIT"; tail -5 $KD/build.log; continue; }
  (cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
  awk -F'\t' 'NR>1 && $2=="tracker" && $4=="predicted no move" && $3 ~ /->agree_/ {split($3,m,"->"); print $1"\t"m[1]"\t"m[2]}' $O/FINDINGS.tsv 2>/dev/null | while IFS= read -r l; do a=${l%%$'\t'*}; grep -q "^$a" $O/EXPECTED_MOVES.tsv || { echo "$l" >> $O/EXPECTED_MOVES.tsv; echo "MOVE_ACCEPTED $l"; }; done
  # a row the kit adds to descriptive_names (DESCRIPTIVE.tsv add) reads agree_descriptive at the gate, where the build's tracker said agree_unverified
  [ -s $O/DESCRIPTIVE.tsv ] && python3 - $O <<'PY'
import sys; O = sys.argv[1]
d = {l.split('\t')[1] for l in open(O + '/DESCRIPTIVE.tsv').read().splitlines()[1:] if l.startswith('add\t')}
L = open(O + '/EXPECTED_MOVES.tsv').read().splitlines(); n = 0
for i, l in enumerate(L[1:], 1):
    q = l.split('\t')
    if q[0] in d and q[2] in ('agree_unverified', 'agree_std'): q[2] = 'agree_descriptive'; L[i] = '\t'.join(q); n += 1
open(O + '/EXPECTED_MOVES.tsv', 'w').write('\n'.join(L) + '\n'); print('DESCRIPTIVE_MOVES', n)
PY
  grep -aE "rows proven" $KD/build.log | grep -q " 0 rows proven" && { echo "EMPTY_KIT $KIT"; continue; }
  [ $(wc -l < $O/LEFT.tsv) -gt 1 ] && { echo "LEFT_ROWS $KIT:"; cut -c1-300 $O/LEFT.tsv; }
  python3 tools/finish_cx1.py $KIT $KD > $KD/finish.out 2>&1; grep TABLE_DEDUP $KD/finish.out; tail -3 $KD/finish.out
  echo "BUILT $KIT"
done
echo ALL_DONE
