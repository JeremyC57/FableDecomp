#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_2B; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_2B
bash $KEEP/build.sh C_STRONG_2B $K/edits.patch --headers --kit-id C_STRONG_2B > $L/build_C_STRONG_2B.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_C_STRONG_2B.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_2B.log; exit 1; }
mkdir -p $KD/logs/control; for f in variants.tsv emurun.txt headrun.txt headrate.txt; do cp $KEEP/kit_C_STRONG_2B/$f $KD/logs/${f%.*}.txt; done; for a in 00979260 0097aae0 00978790 0097abf0 00978a00 00979870; do echo "== $a"; python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B/side.py $KD/_work/obj/$a.head.obj $KD/_work/obj/$a.new.obj; done > $KD/logs/control/copies_head_and_kit.txt
bash $KEEP/afterT.sh C_STRONG_2B > $L/afterT_C_STRONG_2B.log 2>&1
