#!/bin/bash
# grade.sh DIR ADDR... : one.py each source with ROWLEN from INVENTORY
source /tmp/claude-0/s/998039617953/scratchpad/p9_lf4.env; export FABLE_ROOT=$S/wt_lf4; D=$1; shift; cd $S/wt_lf4
for a in "$@"; do n=$(awk -F'\t' -v a=$a '$1==a{print $5}' $MC/INVENTORY.tsv); [ -n "$ROWLEN_OVR" ] && n=$ROWLEN_OVR
 r=$(ROWLEN=$n timeout 300 nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py $D/$a.cpp $a $D/w 2>&1); echo "$a len=$n $(echo "$r" | grep -m1 '^grade\|Error\|error' | cut -c1-150)"; echo "$r" > $D/w/$a.out; done
