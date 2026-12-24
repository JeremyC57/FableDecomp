#!/bin/bash
# trial.sh KEEPFOLDER KIT : (texts already in the worktree) compile every row of rows.txt new and HEAD (one at a time), compare with retail, write HAND.tsv from the two objects. Log lines: EQUAL / DIFF per row
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; . $KEEP/ov.env; cd $W; D=$KEEP/$1; O=$L/hobj_$2/; mkdir -p $O; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
rows=$(cat $D/rows.txt); bash $KEEP/ov/try.sh $rows > $L/ovtry_$2.log 2>&1; for a in $rows; do cp $L/ovtry/$a.obj $O$a.new.obj 2>/dev/null; done
git diff -- rebuild/src rebuild/include > $L/trial_$2.patch; git apply -R $L/trial_$2.patch || exit 1
for a in $rows; do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp); g=$(python3 $KEEP/fl.py $a); timeout 90 nice -n 10 python3 -I $T/c32x/fx/cc.py $f $O$a.head.obj $g 2>&1 | grep -v "^rc=0" | head -3; done
git apply $L/trial_$2.patch || exit 1
echo "rows $(echo $rows | wc -w) EQUAL $(grep -c ' EQUAL' $L/ovtry_$2.log)"; grep -E "differs|not emitted|error C|rc=[1-9]" $L/ovtry_$2.log | cut -c1-250; OBJD=$O python3 $KEEP/callees.py $D $2 | cut -c1-300; echo "## END trial"
