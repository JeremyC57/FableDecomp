#!/bin/bash
# run_event.sh : prep, edit, build, author files, finish.sh for NE3_EVENT_UPDATE_1
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; E=$KEEP/EVENT_UPDATE_1; k=NE3_EVENT_UPDATE_1
bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "## END not clean"; exit 1; }
rm -rf $L/older_event_kit; mv $KITS/$k $L/older_event_kit; cp $E/{$k.tsv,HAND.tsv,NUMBER_SYMBOL.tsv,DESCRIPTIVE.tsv} $L/kit_event/
nice -n 10 python3 $T/naming_batch/respell_batch.py prep $L/kit_event/$k.tsv $KITS/$k 2>&1 | tail -1 | cut -c1-300
git apply $E/edits.patch || { echo "## END apply"; exit 1; }
nice -n 10 python3 $T/naming_batch/respell_batch.py build $L/kit_event/$k.tsv $KITS/$k --hand $L/kit_event/HAND.tsv --headers 2>&1 | tail -6 | cut -c1-420
cp $E/DESCRIPTIVE.tsv $KITS/$k/; cp $L/old_event_kit/EXPECTED_MOVES.tsv $KITS/$k/; cp $E/README_draft.md $KITS/$k/README.md; mkdir -p $KITS/$k/logs; cp $L/kit_event/{$k.tsv,HAND.tsv} $E/edits.patch $KITS/$k/logs/
bash $KEEP/finish.sh $k "land: queue NE3_EVENT_UPDATE_1, the reverb step and libpk's fader take one set of names"
