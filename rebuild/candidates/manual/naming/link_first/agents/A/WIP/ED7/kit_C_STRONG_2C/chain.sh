#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_2C; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_2C
bash $KEEP/build.sh C_STRONG_2C $K/edits.patch --headers --kit-id C_STRONG_2C > $L/build_C_STRONG_2C.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_C_STRONG_2C.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_2C.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/variants.tsv $KD/logs/variants.txt
for f in var2c.py targets.py eh.py; do cp $K/$f $KD/logs/control/; done; cp $K/trial/order.py /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B/rt.py $KD/logs/control/
: > $KD/HDR_AS_HEAD.txt   # no new text has a header note, hdrwarn.py
python3 $K/notes.py $KD; cp $K/extra/VT_ACCEPT.tsv $KD/; bash $KEEP/vtk.sh C_STRONG_2C $KD/_work/obj write > $K/vtk.log 2>&1
bash $KEEP/afterT.sh C_STRONG_2C > $L/afterT_C_STRONG_2C.log 2>&1
