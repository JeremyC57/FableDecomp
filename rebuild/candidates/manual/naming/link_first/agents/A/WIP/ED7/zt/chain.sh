#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=$L/kit_C_ZTREES_1; KD=$KITS/C_ZTREES_1
bash $KEEP/build.sh C_ZTREES_1 $K/edits.patch --kit-id C_ZTREES_1 > $L/build_C_ZTREES_1.log 2>&1
grep -q "build: 18 rows proven" $L/build_C_ZTREES_1.log || { echo "CHAIN STOP: build" > $L/afterT_C_ZTREES_1.log; exit 1; }
mkdir -p $KD/logs; cp $K/var/RESULT.tsv $KD/logs/variants.txt
bash $KEEP/afterT.sh C_ZTREES_1 > $L/afterT_C_ZTREES_1.log 2>&1
