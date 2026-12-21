#!/bin/bash
# build_kits.sh LANE(1|3) KIT... : LF5 build-only stage (mk_lf<n>.sh under the gate slot, POST_BUILD.sh, stock reserved.py). No gate.
n=$1; shift
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf7_$n.env; export FABLE_TOOLS_REPO=$T; cd $S/p9_lf$n
for KIT in "$@"; do
  KD=kits/$KIT; echo "=== BUILD $KIT $(date +%T)"
  [ -f $KD/HAND.tsv ] && [ ! -f $KD/HAND.in ] && [ $n = 1 ] && tail -n +2 $KD/HAND.tsv > $KD/HAND.in
  nice -n 10 bash $FABLE_GATE_SLOT bash /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf22/mk_lf22.sh $KIT $KD > $KD/build.log 2>&1
  grep -E "^build:|^prep:|^--headers|lines left|header policy|BASE=" $KD/build.log
  O=$FABLE_KITS_OUT/$KIT; [ -f $O/OWNERS.tsv ] || { echo "BUILD_FAILED $KIT"; tail -8 $KD/build.log; continue; }
  [ -x $KD/POST_BUILD.sh ] && $KD/POST_BUILD.sh $O
  (cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
  [ -f $O/LEFT.tsv ] && echo "LEFT lines: $(tail -n +2 $O/LEFT.tsv | wc -l)"
done
echo BUILD_ALL_DONE
