#!/bin/bash
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; k=C_STRONG_2D; K=$L/kit_$k; KD=$KITS/$k
bash $KEEP/build.sh $k $K/edits.patch --headers --kit-id $k > $L/build_$k.log 2>&1
grep -q "build: [0-9]* rows proven" $L/build_$k.log || { echo "CHAIN STOP: build" > $L/afterT_$k.log; exit 1; }
mkdir -p $KD/logs; cp $K/extra/*.tsv $KD/; python3 $KEEP/hdrwarn.py $KD > $K/hdrwarn.log 2>&1
python3 $K/notes.py $KD; bash $KEEP/vtk.sh $k $KD/_work/obj write > $K/vtk.log 2>&1
bash $KEEP/afterT.sh $k > $L/afterT_$k.log 2>&1
