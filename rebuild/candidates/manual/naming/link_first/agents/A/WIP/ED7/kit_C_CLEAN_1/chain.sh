#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=C_CLEAN_1; K=$L/kit_$k; KD=$KITS/$k
bash $KEEP/build.sh $k $K/edits.patch --headers --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/extra/*.tsv $KD/ 2>/dev/null; cp $K/variants.tsv $KD/logs/variants.txt; cp $K/varo.py $K/mkt.py $K/varr.py $K/selflink.py $K/emu_flag.py $K/emu_valid.py $KEEP/runtest.py $KD/logs/control/; cp $K/emu_subtitle.txt $KD/logs/00443e20_004942a2.emu_valid.txt; cp $K/measured.py $K/RUN.txt $KD/logs/control/; cp $K/ms.txt $KD/logs/measured.txt; cp $K/log/selflink.txt $KD/logs/; python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1
grep -q 'in the kit \[\]' $K/hdrwarn.log && : > $KD/HDR_AS_HEAD.txt   # before the strict run, so that all rows are graded with strict headers
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $KD $L/out_$k > $KD/logs/precheck.log 2>&1; bash $KEEP/restore.sh > /dev/null; echo CHAIN ALL DONE >> $L/afterT_$k.log
cp $K/README.body.md $KD/README.md
