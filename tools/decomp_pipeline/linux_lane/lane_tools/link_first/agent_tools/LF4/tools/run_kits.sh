#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/p9_lf4.env; export FABLE_TOOLS_REPO=$T; cd $S/p9_lf4
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_lf4
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== $KIT $(date +%T)"
  nice -n 10 bash $FABLE_GATE_SLOT bash tools/mk_lf4.sh $KIT $KD > $KD/build.log 2>&1
  grep -E "^build:|^prep:|^--headers" $KD/build.log
  O=$FABLE_KITS_OUT/$KIT; [ -f $O/OWNERS.tsv ] || { echo "BUILD_FAILED $KIT"; tail -5 $KD/build.log; continue; }
  (cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
  python3 tools/finish_lf4.py $KIT $KD > /dev/null
  nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $KIT 2>&1 | tail -2
  tools/post_gate.sh $KIT $KD | head -3
done
echo ALL_DONE
