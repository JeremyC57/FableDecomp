#!/usr/bin/env bash
# q3_509.sh <name> <batch...>: NF510 tracker dry run (A = tree, B = tree + overlay of the batches together, catalog lines first, then
# rows / SELF_SYMBOLS / TABLE_CHANGES / DATUM_WITNESSES / DESCRIPTIVE / CATALOG_FIELDS: mkovl509). The tracker copy is regenerated first. Never beside a compile.
: ${S:?}; W=$S/w22/agentNF528; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
n=$1; shift; python3 tracker/mkns502.py tracker/ns509.py > work/mkns_q3_$n.log 2>&1
python3 $CLEAN $W $W/work/ovl_$n $W/work/trk_${n}_A $W/work/trk_${n}_B > /dev/null 2>&1
python3 tracker/mkovl509.py $W/work/ovl_$n CATALOG.tsv $(for b in "$@"; do case $b in */*) echo $b;; *) echo batches/$b;; esac; done) > work/ovl_$n.log 2>&1
bash tracker/trackdry509.sh $n $W/work/ovl_$n > work/trackdry_$n.out 2>&1
echo done > work/q3_$n.done
