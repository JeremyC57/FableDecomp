#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_1B
bash $KEEP/build.sh C_STRONG_1B $K/edits.patch --headers --kit-id C_STRONG_1B > $L/build_C_STRONG_1B.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_C_STRONG_1B.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_1B.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/side_00775c60.txt $KD/logs/control/copies_00775c60_head_and_kit.txt; cp $K/var/RESULT_1B.tsv $KD/logs/variants.txt
bash $K/vtlog.sh C_STRONG_1B $KD/logs/class_tables.txt > $K/vtlog.out 2>&1
bash $KEEP/afterT.sh C_STRONG_1B > $L/afterT_C_STRONG_1B.log 2>&1
