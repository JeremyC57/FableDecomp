#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1D; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_1D
bash $KEEP/build.sh C_STRONG_1D $K/edits.patch --headers --kit-id C_STRONG_1D > $L/build_C_STRONG_1D.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_C_STRONG_1D.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_1D.log; exit 1; }
mkdir -p $KD/logs/control; cat $K/variants.tsv $K/variants2.tsv > $KD/logs/variants.txt; for a in 0057de57 0057df85; do echo "== $a"; python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B/side.py $KD/_work/obj/$a.head.obj $KD/_work/obj/$a.new.obj; done > $KD/logs/control/copies_head_and_kit.txt
bash $KEEP/afterT.sh C_STRONG_1D > $L/afterT_C_STRONG_1D.log 2>&1
