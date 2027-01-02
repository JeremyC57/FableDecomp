#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=C_SMALLVEC_1; K=$L/kit_$k; KD=$KITS/$k
bash $KEEP/build.sh $k $K/edits.patch --headers --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs/control; cp $K/variants.tsv $KD/logs/variants.txt; cp $K/{mk,ordu,ord,why,copies,varm,selflink,reach,home_report}.py $K/equiv_all.sh $K/prebuild.sh $K/RUN.txt $KEEP/runtest.py $KD/logs/control/; cp $K/ordu.txt $KD/logs/order.txt; cp $K/ord.txt $KD/logs/order_0066b370.txt; cp $K/copies.txt $K/prebuild.txt $K/selflink.txt $KD/logs/; (echo "depth file"; cat $K/reach.txt; echo; cat $K/equiv.txt; cat $K/why.txt; cat $K/reach_rows.txt) > $KD/logs/header_reach.txt; python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1
grep -q 'in the kit \[\]' $K/hdrwarn.log && : > $KD/HDR_AS_HEAD.txt   # before the strict run, so that all rows are graded with strict headers
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $KD $L/out_$k > $KD/logs/precheck.log 2>&1; bash $KEEP/restore.sh > /dev/null; PYTHONPATH=$KEEP:$S/oc/pyemu:$K python3 $K/home_report.py $KD > $KD/logs/home_change.txt 2>&1; echo CHAIN ALL DONE >> $L/afterT_$k.log
cp $K/README.body.md $KD/README.md
