#!/bin/bash
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; export FABLE_TOOLS_REPO=$T; cd $S/p9_cx1
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== $KIT $(date +%T)"
  nice -n 10 bash $FABLE_GATE_SLOT bash tools/mk_cx1.sh $KIT $KD > $KD/build.log 2>&1
  grep -E "^build:|^prep:|^--headers" $KD/build.log
  O=$FABLE_KITS_OUT/$KIT; [ -f $O/OWNERS.tsv ] || { echo "BUILD_FAILED $KIT"; tail -5 $KD/build.log; continue; }
  (cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
  # tracker moves the build did not predict but that only improve (-> agree_*): accept into EXPECTED_MOVES, print them
  awk -F'\t' 'NR>1 && $2=="tracker" && $4=="predicted no move" && $3 ~ /->agree_/ {split($3,m,"->"); print $1"\t"m[1]"\t"m[2]}' $O/FINDINGS.tsv 2>/dev/null | while IFS= read -r l; do a=${l%%$'\t'*}; grep -q "^$a" $O/EXPECTED_MOVES.tsv || { echo "$l" >> $O/EXPECTED_MOVES.tsv; echo "MOVE_ACCEPTED $l"; }; done
  grep -aE "rows proven" $KD/build.log | grep -q " 0 rows proven" && { echo "EMPTY_KIT $KIT: not gating"; continue; }
  [ $(wc -l < $O/LEFT.tsv) -gt 1 ] && { echo "LEFT_ROWS $KIT:"; cut -c1-300 $O/LEFT.tsv; }
  python3 tools/finish_cx1.py $KIT $KD | grep TABLE_DEDUP
  nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $KIT 2>&1 | tail -2
  tools/post_gate.sh $KIT $KD | head -3
done
echo ALL_DONE
