#!/bin/bash
# grade.sh DIR ADDR... : one.py each source with ROWLEN from INVENTORY
source $S/p8_mch.env; export FABLE_ROOT=$S/wt_p2_root; D=$1; shift; cd $S/wt_p2_root
for a in "$@"; do n=$(awk -F'\t' -v a=$a '$1==a{print $5}' $MC/INVENTORY.tsv); [ -n "$ROWLEN_OVR" ] && n=$ROWLEN_OVR
 r=$(ROWLEN=$n timeout 300 nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py $D/$a.cpp $a $D/w 2>&1); echo "$a len=$n $(echo "$r" | grep -m1 '^grade\|Error\|error' | cut -c1-150)"; echo "$r" > $D/w/$a.out; done
