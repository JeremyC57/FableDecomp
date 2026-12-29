#!/bin/bash
# szrun.sh KIT.. : edit, build and finish the size kits, one after another
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S PYTHONDONTWRITEBYTECODE=1; . $S/lanes/ED2.env
for K in "$@"; do cd $W; bash $KEEP/restore.sh; git fetch -q origin; git checkout -q --detach origin/FullDecomp || exit 1; D=$L/kit_$K
 python3 $S/oc/szins.py $D/ROWLIST || exit 1; git diff --binary > $D/edits.patch; date -u +%T
 bash $KEEP/build.sh $K $D/edits.patch --kit-id $K; date -u +%T; bash $KEEP/finish.sh $K; date -u +%T; echo "SZRUN $K done"; done
