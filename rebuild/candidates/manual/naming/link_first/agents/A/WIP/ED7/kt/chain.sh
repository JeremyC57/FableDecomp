#!/bin/bash
# chain.sh KIT : build, strict headers decided, afterT (3d strict 6b 7b tests pk pre-check), logs, home_change. moves_expected.txt must stand in the kit folder before the build; compared with the tracker's moves at the end
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=$1; export K=$L/kit_$k PYTHONPATH=$KEEP:$S/oc/pyemu; KD=$KITS/$k; T=$KEEP/kt
[ -s $K/moves_expected.txt ] || { echo "CHAIN STOP: no moves_expected.txt" > $L/afterT_$k.log; exit 1; }
bash $KEEP/build.sh $k $K/edits.patch --headers --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs/control; [ -d $K/nr ] && { python3 $T/newrow.py $KD $K/nr ${W%/} "$FABLE_EXE" > $K/log_newrow.txt 2>&1 || { echo "CHAIN STOP: new row" > $L/afterT_$k.log; exit 1; }; };  cp $K/src.py $K/tests.py $K/notes.py $K/RUN.txt $T/*.py $T/*.sh $KEEP/aligncheck.py $KEEP/runtest.py $KD/logs/control/; cp $K/variants.tsv $KD/logs/variants.txt; cp $K/prebuild.txt $K/selflink.txt $K/moves_expected.txt $KD/logs/; [ -f $K/switches.py ] && cp $K/switches.py $KD/logs/control/; for f in $(ls $K/log_*.txt 2>/dev/null); do cp $f $KD/logs/; done
(grep -v "none$\|^#done" $K/copies.txt; echo "copies are listed; objects read without a copy: $(grep -c "none$" $K/copies.txt)") > $KD/logs/copies.txt; (cat $K/equiv.txt; echo "depth file (first 1500 lines of $(wc -l < $K/reach.txt))"; head -1500 $K/reach.txt) > $KD/logs/header_reach.txt
python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1; grep -o 'in the kit .*' $K/hdrwarn.log | grep -oE '[0-9a-f]{8}' > $KD/HDR_AS_HEAD.txt
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
grep "^MOVE" $L/out_$k/tracker.txt | awk -F'\t' '{print $2"\t"$3"\t"$5}' | sort > $K/moves_tracker.txt; grep -v "^none$" $K/moves_expected.txt | sort | diff - $K/moves_tracker.txt > $K/moves_diff.txt && echo "MOVES: expected and tracker equal" >> $L/afterT_$k.log || { echo "MOVES DIFFER"; cat $K/moves_diff.txt; } >> $L/afterT_$k.log; cp $K/moves_tracker.txt $KD/logs/
bash $KEEP/restore.sh > /dev/null; python3 $T/home_report.py $KD > $KD/logs/home_change.txt 2>&1; echo CHAIN ALL DONE >> $L/afterT_$k.log
