#!/usr/bin/env bash
# queue3_508.sh <batch...>: NF508 tracker dry runs (A = tree, B = tree + overlay with the batch, catalog lines first), one batch at a time;
# the tracker copy is regenerated first (HEAD moves). Never beside a compile.
: ${S:?}; W=$S/w22/agentNF520; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 tracker/mkns502.py tracker/ns508.py > work/mkns_q3.log 2>&1
for b in "$@"; do
  python3 $CLEAN $W $W/work/ovl_$b $W/work/trk_${b}_A $W/work/trk_${b}_B > /dev/null 2>&1
  python3 tracker/mkovl504.py $W/work/ovl_$b CATALOG.tsv batches/$b > work/ovl_$b.log 2>&1
  bash tracker/trackdry508.sh $b $W/work/ovl_$b > work/trackdry_$b.out 2>&1
done
echo done > work/queue3_$1.done
