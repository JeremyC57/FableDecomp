#!/usr/bin/env bash
# job519_4.sh: tracker dry runs (A = tree, B = overlay with CATALOG.tsv first): A1, B1, ALL. Never beside a compile.
: ${S:?}; W=$S/w22/agentNF530; cd $W; export PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
bash tools/base512.sh > work/base512b.out 2>&1
for t in A1 B1 ALL; do
  python3 $CLEAN $W $W/work/ovl_$t $W/work/trk_${t}_A $W/work/trk_${t}_B > /dev/null 2>&1
  case $t in ALL) bs="batches/A1 batches/B1";; *) bs="batches/$t";; esac
  python3 tracker/mkovl515.py $W/work/ovl_$t $W/CATALOG.tsv - $bs > work/ovl_$t.log 2>&1
  bash tracker/trackdry512.sh $t $W/work/ovl_$t > work/trackdry_$t.out 2>&1
done
echo done > work/job519_4.done
