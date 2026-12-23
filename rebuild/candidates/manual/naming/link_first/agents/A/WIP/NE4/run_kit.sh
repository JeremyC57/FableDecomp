#!/bin/bash
# run_kit.sh KIT KEEPFOLDER "ship subject" : prep, edit, build, author files, finish.sh. KEEPFOLDER holds KIT.tsv, HAND.tsv, edits.patch, README_draft.md and, when used, NUMBER_SYMBOL.tsv, DESCRIPTIVE.tsv, EXPECTED_MOVES.tsv
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; E=$KEEP/$2; D=$L/kit_$k
CC=(); [ -f $E/CENSUS_OWN ] && CC=(--cache $L/censusroot/census/cache); bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "## END not clean"; exit 1; }; echo "base $(git log --oneline -1 | cut -c1-90)"
rm -rf "$L/older_$k"; [ ! -d $KITS/$k ] || mv $KITS/$k $L/older_$k; mkdir -p $D; for f in $k.tsv HAND.tsv NUMBER_SYMBOL.tsv CATALOG_EDITS.tsv HOME_CHANGE.tsv; do [ -f $E/$f ] && cp $E/$f $D/; done
nice -n 10 python3 $T/naming_batch/respell_batch.py prep $D/$k.tsv $KITS/$k "${CC[@]}" 2>&1 | tail -1 | cut -c1-300
git apply $E/edits.patch || { echo "## END apply"; exit 1; }
P1=rebuild/build_candidates.ps1; [ -s $E/CATALOG_EDITS.tsv ] && { python3 $KEEP/cat_apply.py $E/CATALOG_EDITS.tsv || { echo "## END catalog"; exit 1; }; git update-index --assume-unchanged $P1; }   # as mk_cx1.sh
nice -n 10 python3 $T/naming_batch/respell_batch.py build $D/$k.tsv $KITS/$k --hand $D/HAND.tsv --headers "${CC[@]}" 2>&1 | tail -8 | cut -c1-420; git update-index --no-assume-unchanged $P1; [ -f $KITS/$k/rows.txt ] || { bash $KEEP/restore.sh; echo "## END the builder made no kit"; exit 1; }; echo "-- FINDINGS"; cat $KITS/$k/FINDINGS.tsv | head -40; echo "-- builder's EXPECTED_MOVES"; head -20 $KITS/$k/EXPECTED_MOVES.tsv
for f in DESCRIPTIVE.tsv EXPECTED_MOVES.tsv CATALOG_EDITS.tsv HOME_CHANGE.tsv MANIFEST_RELABEL.tsv LABELS.tsv; do [ -f $E/$f ] && cp $E/$f $KITS/$k/; done; sed "s/Built at BASE/Built at $(git rev-parse --short=10 HEAD)/" $E/README_draft.md > $KITS/$k/README.md; mkdir -p $KITS/$k/logs; cp $D/{$k.tsv,HAND.tsv} $E/edits.patch $KITS/$k/logs/
[ -f $E/EXTRA_TABLE.tsv ] && cat $E/EXTRA_TABLE.tsv >> $KITS/$k/TABLE_CHANGES.tsv; [ -f $E/VT_ACCEPT.tsv ] && cp $E/VT_ACCEPT.tsv $KITS/$k/; for f in $E/class_table.patch $E/home_change.patch; do [ -f $f ] && cp $f $KITS/$k/; done; [ -f $E/pairs.log ] && cp $E/pairs.log $KITS/$k/logs/; [ -f $E/unitcmp.log ] && cp $E/unitcmp.log $KITS/$k/logs/; [ -f $E/mutants.log ] && cp $E/mutants.log $KITS/$k/logs/
echo "-- class tables"; bash $KEEP/vtk.sh $k $KITS/$k/_work/obj write
bash $KEEP/finish.sh $k "$3"
