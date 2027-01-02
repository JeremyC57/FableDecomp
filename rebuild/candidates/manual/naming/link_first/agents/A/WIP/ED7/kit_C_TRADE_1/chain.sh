#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=C_TRADE_1; K=$L/kit_$k; KD=$KITS/$k
bash $KEEP/build.sh $k $K/edits.patch --headers --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/extra/*.tsv $KD/; cp $K/variants.tsv $KD/logs/variants.txt; cp $K/var.py $KEEP/runtest.py $K/runall.py $K/strtab.py $KD/logs/control/; python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1
grep -q 'in the kit \[\]' $K/hdrwarn.log && : > $KD/HDR_AS_HEAD.txt   # before the strict run, so that all rows are graded with strict headers
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
: ; bash $KEEP/restore.sh > /dev/null; echo CHAIN ALL DONE >> $L/afterT_$k.log
