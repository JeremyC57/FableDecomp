#!/bin/bash
# gate_kits.sh KIT... : PB1 gate stage on a built kit (finish_lf15.py, gd_gate.sh under the gate slot, post_gate.sh).
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_pb1.env; export FABLE_TOOLS_REPO=$T; cd $S/p9_pb1
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== GATE $KIT $(date +%T)"
  O=$FABLE_KITS_OUT/$KIT
  for f in RELABEL:MANIFEST_RELABEL MOVES_ADD:EXPECTED_MOVES; do s=${f%%:*}; d=${f##*:}; [ -s $KD/$s.tsv ] || continue
    while IFS= read -r l; do grep -qxF "$l" $O/$d.tsv || echo "$l" >> $O/$d.tsv; done < $KD/$s.tsv; done
  [ $(grep -c . $KD/LOCAL_MODEL_CLEANUP.tsv 2>/dev/null || echo 0) -gt 1 ] && cp $KD/LOCAL_MODEL_CLEANUP.tsv $O/
  python3 $S/p9_pb1/tools/finish_pb1.py $KIT $KD > /dev/null || { echo "FINISH_FAILED $KIT"; continue; }
  nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $KIT 2>&1 | tail -3
  $S/p9_pb1/tools/post_gate.sh $KIT $KD | head -3
done
echo GATE_ALL_DONE
