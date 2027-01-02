#!/bin/bash
# ce.sh KIT : the kit's CATALOG_EDITS.tsv into the tree's catalog (gate step 1b), for the checks that run with the kit's texts in the tree; restore.sh takes it back
bash $KEEP/nr.sh $1
[ -s "$L/kit_$1/CATALOG_EDITS.tsv" ] || exit 0; mkdir -p $L/w/ce; cp $L/kit_$1/CATALOG_EDITS.tsv $L/w/ce/; python3 $W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/catalog_edits.py $L/w/ce $W
