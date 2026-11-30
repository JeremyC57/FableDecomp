#!/usr/bin/env bash
# ng500.sh <b>: name_gate.py on every unit row HEAD (orig/) and NEW (rows/), from the vtunit sandbox root (the thin rows' include sees the
# NEW owner), LANDVERIFY_WORK under work/vt_<b>/ng; outputs batches/<b>/evidence/ng500/<a>_{h,n}.txt. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF512; b=$1; B=$W/batches/$b; V=$W/work/vt_$b; source $S/wine/env.sh >/dev/null 2>&1; export S
export FABLE_ROOT=$V/root LANDVERIFY_WORK=$V/ngwd PYTHONDONTWRITEBYTECODE=1; mkdir -p $B/evidence/ng500 $V/ngwd; cd $V/root
NG=tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py
while IFS=$'\t' read -r a v old new rest; do
  [ "$a" = address ] && continue
  t=$B/orig/tests/${a}_test.cpp; ta=(); [ -f $t ] && ta=(--test $t)
  timeout 900 python3 $NG $a $B/orig/rows/$a.cpp "$old" "${ta[@]}" > $B/evidence/ng500/${a}_h.txt 2>&1
  timeout 900 python3 $NG $a $B/rows/$a.cpp "$new" "${ta[@]}" > $B/evidence/ng500/${a}_n.txt 2>&1
done < $B/RESULTS.tsv
echo done > $V/ng.done
