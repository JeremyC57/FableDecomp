#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_2A; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_2A
bash $KEEP/build.sh C_STRONG_2A $K/edits.patch --headers --kit-id C_STRONG_2A > $L/build_C_STRONG_2A.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_C_STRONG_2A.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_2A.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/variants.tsv $KD/logs/variants.txt; for a in 00ba5260 00ba6240 00ba48f0 00ba2350 00b38890 009d8ad0 009d8b40; do echo "== $a"; python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B/side.py $KD/_work/obj/$a.head.obj $KD/_work/obj/$a.new.obj; done > $KD/logs/control/copies_head_and_kit.txt
bash $KEEP/afterT.sh C_STRONG_2A > $L/afterT_C_STRONG_2A.log 2>&1
