#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=$L/kit_C_USED_2; KD=$KITS/C_USED_2
bash $KEEP/build.sh C_USED_2 $K/edits.patch --kit-id C_USED_2 > $L/build_C_USED_2.log 2>&1
grep -q "build: 53 rows proven" $L/build_C_USED_2.log || { echo "CHAIN STOP: build" > $L/afterT_C_USED_2.log; exit 1; }
mkdir -p $KD/logs; cp $K/var/RESULT.tsv $KD/logs/variants.txt; cp $K/today.txt $KD/logs/tests_on_todays_objects.txt; cp $KEEP/used/kit2/conv.txt $KD/logs/calling_convention.txt; cp $K/other7.txt $KD/logs/seven_other_copies.txt
bash $KEEP/afterT.sh C_USED_2 > $L/afterT_C_USED_2.log 2>&1
