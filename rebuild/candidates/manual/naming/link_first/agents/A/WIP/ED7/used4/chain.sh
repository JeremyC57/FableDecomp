#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=C_USED_4; K=$L/kit_$k; KD=$KITS/$k
bash $KEEP/build.sh $k $K/edits.patch --headers --harmless $K/harm --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs/control $KD/logs/emu; cp $K/variants.tsv $KD/logs/variants.txt; cp $K/{varm,mkt,selflink,reach,home_report,mkrows,members,final,emu_transfer,mkdiff,mkcures}.py $K/equiv_all.sh $K/RUN.txt $L/kit_USED4/trf.py $KEEP/runtest.py $KD/logs/control/; cp $K/prebuild.sh $KD/logs/control/; sed -n '/^00431102/,$p' $K/pre_all.log > $KD/logs/prebuild.txt; cp $K/log/selflink.txt $K/log/object.txt $K/log/copies.tsv $K/log/pairs.txt $KD/logs/; cp $K/emu/0*.txt $KD/logs/emu/; (echo "depth file"; cat $K/reach.txt; echo; cat $K/equiv.txt; cat $K/reach_rows.txt) > $KD/logs/header_reach.txt; PYTHONPATH=$KEEP:$K python3 $K/home_report.py $KD > $KD/logs/home_change.txt 2>&1; python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1
grep -q 'in the kit \[\]' $K/hdrwarn.log && : > $KD/HDR_AS_HEAD.txt   # before the strict run, so that all rows are graded with strict headers
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $KD $L/out_$k > $KD/logs/precheck.log 2>&1; bash $KEEP/restore.sh > /dev/null; echo CHAIN ALL DONE >> $L/afterT_$k.log
cp $K/README.body.md $KD/README.md
