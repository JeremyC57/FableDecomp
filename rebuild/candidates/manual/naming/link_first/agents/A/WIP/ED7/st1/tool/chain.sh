#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1; KD=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/codex_review/kits/C_STRONG_1
bash $KEEP/build.sh C_STRONG_1 $K/edits.patch --kit-id C_STRONG_1 > $L/build_C_STRONG_1.log 2>&1
grep -q "build: 10 rows proven" $L/build_C_STRONG_1.log || { echo "CHAIN STOP: build" > $L/afterT_C_STRONG_1.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/DIFFCOPY_OK.txt $KD/; cp $K/link_order_first_add.tsv $K/eh_table.txt $KD/logs/; cp $K/hc/emu.txt $K/hc/emu_listflag.py $K/hc/emu_valid.py $KD/logs/control/
(head -1 $K/var/RESULT_008a86c0.tsv; for f in $K/var/RESULT_*.tsv; do tail -n +2 $f; done) > $KD/logs/variants.txt
bash $KEEP/afterT.sh C_STRONG_1 > $L/afterT_C_STRONG_1.log 2>&1
