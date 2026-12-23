#!/bin/bash
# mk6.sh KIT KDIR [--headers]: build a kit from KDIR (edits.patch, HAND.tsv, HANDOWN.in, KIT.tsv, side inputs) at origin/FullDecomp in $W
KIT=$1; K=$L/kb/$KIT; rm -rf $K; mkdir -p $K; cp $2/* $K/; OUT=$KITS/$KIT; RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py; cd $W || exit 1; export FABLE_CENSUS_CACHE=$CENSUS_CACHE
$L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch $KEEP/GEN_SDK_3/edits.patch $S/keep/MAIN/gate_patches_3.patch; git fetch -q origin && git checkout -q --detach origin/FullDecomp || exit 1; echo "AT $(git rev-parse --short=10 HEAD)"; rm -rf $OUT; mkdir -p $OUT/logs
[ -n "$GP" ] && { git checkout -q -- tools; git apply $GP || exit 1; }; python3 $RB prep $K/KIT.tsv $OUT --cache $CENSUS_CACHE 2>&1 | tail -4
git apply $K/edits.patch || { echo PATCH_FAILS; exit 1; }
rm -rf $K/src $K/new; mkdir -p $K/src; for a in $(cut -f1 $K/HANDOWN.in | sort -u); do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp); cp $f $K/src/$a.cpp; t=$(ls rebuild/tests/*/*/*_${a}_test.cpp); cp $t $K/src/${a}_test.cpp; git checkout -q -- $f $t; done
# new files of the patch (respell_batch builds edits only): kept beside the sources, staged by post6.py
git ls-files --others --exclude-standard rebuild/include > $K/newfiles.txt; while read f; do mkdir -p $K/new/$(dirname $f); mv $f $K/new/$f; done < $K/newfiles.txt
nice -n 5 python3 $RB build $K/KIT.tsv $OUT --hand $K/HAND.tsv --kit-id $KIT $3 --cache $CENSUS_CACHE 2>&1 | tail -20; echo BUILD_END; [ -f $OUT/FILES.tsv ] || exit 2
cp $K/HAND.tsv $K/HANDOWN.in $K/KIT.tsv $K/edits.patch $OUT/logs/; rm -rf $K/_work; mv $OUT/_work $K/_work
[ -s $K/HANDOWN.in ] && { python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/CX1/handown.py $K $OUT || exit 4; }
python3 $L/post6.py $K $OUT $KIT; cp $K/README.md $OUT/README.md 2>/dev/null; sort -u -o $OUT/rows.txt $OUT/rows.txt; wc -l $OUT/rows.txt $OUT/LEFT.tsv; du -sh $OUT
