#!/bin/bash
# build_kits.sh KIT... : PB1 build-only stage (mk_pb1.sh under the gate slot, POST_BUILD.sh, reserved.py). No gate.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_pb1.env; export FABLE_TOOLS_REPO=$T; cd $S/p9_pb1
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== BUILD $KIT $(date +%T)"
  nice -n 10 bash $FABLE_GATE_SLOT bash $S/p9_pb1/tools/mk_pb1.sh $KIT $KD > $KD/build.log 2>&1
  grep -E "^build:|^prep:|^--headers|lines left|header policy|BASE=|tracker check" $KD/build.log
  O=$FABLE_KITS_OUT/$KIT; [ -f $O/OWNERS.tsv ] || { echo "BUILD_FAILED $KIT"; tail -8 $KD/build.log; continue; }
  [ -x $KD/POST_BUILD.sh ] && $KD/POST_BUILD.sh $O
  (cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
  [ -f $O/LEFT.tsv ] && echo "LEFT lines: $(tail -n +2 $O/LEFT.tsv | wc -l)"
done
echo BUILD_ALL_DONE
