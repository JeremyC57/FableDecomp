#!/bin/bash
# pa.sh OBJ_A OBJ_B : for every pick-any symbol of A also defined in B, comdat_cmp; prints counts and non-identical ones
source /opt/fable_lane/p9_b7.env; CC=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py
T=$S/p9_b7/tools; n=0; m=0
python3 $T/syms.py $2 | awk '$1!="U"{print $2}' | sort > $S/p9_b7/.pa_b
for s in $(python3 $T/syms.py $1 | awk '$1=="P"{print $2}' | sort | comm -12 - $S/p9_b7/.pa_b); do
  n=$((n+1)); r=$(python3 $CC "$s" $1 $2 2>&1 | tail -1); [ "$r" = IDENTICAL ] || { m=$((m+1)); echo "  $r $s"; }; done
echo "shared $n differ $m"
