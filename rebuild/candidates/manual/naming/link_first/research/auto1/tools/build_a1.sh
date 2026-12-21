#!/bin/bash
# build_a1.sh KIT : AUTO1 build stage (mk_auto1.sh under the gate slot, POST_BUILD.sh, reserved.py), kit input $S/auto1/kits_in/KIT
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/pilot.env
KIT=$1; KD=$S/auto1/kits_in/$KIT; O=$FABLE_KITS_OUT/$KIT; echo "=== BUILD $KIT $(date +%T)"
nice -n 10 bash $FABLE_GATE_SLOT bash $S/auto1/tools/mk_auto1.sh $KIT $KD > $KD/build.log 2>&1
grep -E "^build:|^prep:|^--headers|lines left|header policy|BASE=" $KD/build.log
[ -f $O/OWNERS.tsv ] || { echo "BUILD_FAILED $KIT"; tail -8 $KD/build.log; exit 1; }
[ -x $KD/POST_BUILD.sh ] && $KD/POST_BUILD.sh $O
(cd $FABLE_ROOT && python3 $P/autoport/reserved.py --kit $O 2>&1 | tail -1)
[ -f $O/LEFT.tsv ] && echo "LEFT lines: $(tail -n +2 $O/LEFT.tsv | wc -l)"
git -C $FABLE_ROOT checkout -q -- . ; git -C $FABLE_ROOT status --porcelain | head -3
echo BUILD_DONE $(date +%T)
