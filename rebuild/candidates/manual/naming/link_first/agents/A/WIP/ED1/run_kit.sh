#!/bin/bash
# run_kit.sh KIT KEEPFOLDER "ship subject" : prep, edit, build, author files, finish.sh. KEEPFOLDER holds KIT.tsv, HAND.tsv, edits.patch, README_draft.md and, when used, NUMBER_SYMBOL.tsv, DESCRIPTIVE.tsv, EXPECTED_MOVES.tsv
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; E=$KEEP/$2; D=$L/kit_$k
export FABLE_RUN=1; exec 9>$L/run_kit.lock; flock -n 9 || { echo "## END another run_kit.sh is still running"; exit 1; }
CC=(); PD=(); [ -f $E/PKD.tsv ] && PD=(--pk-debt $E/PKD.tsv); [ -d $E/harmless ] && PD+=(--harmless $E/harmless); [ -f $E/MODEL.tsv ] && PD+=(--model $E/MODEL.tsv); [ -f $E/CENSUS_OWN ] && CC=(--cache $L/censusroot/census/cache); bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "## END not clean"; exit 1; }; echo "base $(git log --oneline -1 | cut -c1-90)"
rm -rf "$L/older_$k"; [ ! -d $KITS/$k ] || mv $KITS/$k $L/older_$k; mkdir -p $D; for f in $k.tsv HAND.tsv NUMBER_SYMBOL.tsv CATALOG_EDITS.tsv HOME_CHANGE.tsv LEAFEQ_SITE.tsv; do [ -f $E/$f ] && cp $E/$f $D/; done
nice -n 10 python3 $T/naming_batch/respell_batch.py prep $D/$k.tsv $KITS/$k "${CC[@]}" 2>&1 | tail -1 | cut -c1-300
git apply $E/edits.patch || { echo "## END apply"; exit 1; }
P1=rebuild/build_candidates.ps1; [ -s $E/CATALOG_EDITS.tsv ] && { python3 $KEEP/cat_apply.py $E/CATALOG_EDITS.tsv || { echo "## END catalog"; exit 1; }; git update-index --assume-unchanged $P1; }   # as mk_cx1.sh
nice -n 10 python3 $KEEP/rb.py build $D/$k.tsv $KITS/$k --hand $D/HAND.tsv --headers "${CC[@]}" "${PD[@]}" 2>&1 | tee $L/build_$k.log | tail -8 | cut -c1-1500; git update-index --no-assume-unchanged $P1; [ -f $KITS/$k/rows.txt ] || { bash $KEEP/restore.sh; echo "## END the builder made no kit"; exit 1; }; echo "-- FINDINGS"; cat $KITS/$k/FINDINGS.tsv | head -40; echo "-- builder's EXPECTED_MOVES"; head -20 $KITS/$k/EXPECTED_MOVES.tsv
for f in DESCRIPTIVE.tsv EXPECTED_MOVES.tsv CATALOG_EDITS.tsv HOME_CHANGE.tsv MANIFEST_RELABEL.tsv LABELS.tsv NOHOME_BOOK.tsv; do [ -f $E/$f ] && cp $E/$f $KITS/$k/; done; sed "s/Built at BASE/Built at $(git rev-parse --short=10 HEAD)/" $E/README_draft.md > $KITS/$k/README.md; mkdir -p $KITS/$k/logs; cp $D/{$k.tsv,HAND.tsv} $E/edits.patch $KITS/$k/logs/
[ -f $E/RESIDUAL_OK.tsv ] && { R1=$KITS/$k/RESIDUAL_OK.tsv; [ -f $R1 ] && tail -n +2 $E/RESIDUAL_OK.tsv >> $R1 || cp $E/RESIDUAL_OK.tsv $R1; }; [ -f $E/EXTRA_SELF.tsv ] && cat $E/EXTRA_SELF.tsv >> $KITS/$k/SELF_SYMBOLS.tsv; [ -f $E/comdat_cmp.log ] && cp $E/comdat_cmp.log $KITS/$k/logs/; [ -f $E/EXTRA_TABLE.tsv ] && cat $E/EXTRA_TABLE.tsv >> $KITS/$k/TABLE_CHANGES.tsv; [ -f $E/VT_ACCEPT.tsv ] && cp $E/VT_ACCEPT.tsv $KITS/$k/; for f in $E/class_table.patch $E/home_change.patch; do [ -f $f ] && cp $f $KITS/$k/; done; [ -f $E/pairs.log ] && cp $E/pairs.log $KITS/$k/logs/; [ -f $E/unitcmp.log ] && cp $E/unitcmp.log $KITS/$k/logs/; [ -f $E/mutants.log ] && cp $E/mutants.log $KITS/$k/logs/
[ -f $E/EXPECTED_MOVES.tsv ] || python3 $KEEP/fixmoves.py $KITS/$k
[ -f $E/EXTRA_MOVES.tsv ] && cat $E/EXTRA_MOVES.tsv >> $KITS/$k/EXPECTED_MOVES.tsv
[ -f $E/EXTRA_DIFFCOPY_OK.txt ] && cat $E/EXTRA_DIFFCOPY_OK.txt >> $KITS/$k/DIFFCOPY_OK.txt
echo "-- class tables"; bash $KEEP/vtk.sh $k $KITS/$k/_work/obj write
bash $KEEP/finish.sh $k "$3"
