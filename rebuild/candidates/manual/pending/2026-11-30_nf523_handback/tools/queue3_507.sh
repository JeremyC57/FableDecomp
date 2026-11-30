#!/usr/bin/env bash
# queue3_507.sh: NF507 tracker dry runs (A = tree, B = tree + overlay with the batch, catalog lines first), one batch at a time.
: ${S:?}; W=$S/w22/agentNF523; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
for b in Q1 V5 P3; do
  python3 $CLEAN $W $W/work/ovl_$b $W/work/trk_${b}_A $W/work/trk_${b}_B > /dev/null 2>&1
  python3 tracker/mkovl504.py $W/work/ovl_$b CATALOG.tsv batches/$b > work/ovl_$b.log 2>&1
  bash tracker/trackdry505.sh $b $W/work/ovl_$b > work/trackdry_$b.out 2>&1
done
echo done > work/queue3.done
