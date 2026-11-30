#!/usr/bin/env bash
# relink491.sh <batch...>: rerun linkgate438 + linkv481 on each batch's FINAL rows.txt (after finalize trimmed it), serially. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF515; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
for b in "$@"; do
  timeout 900 python3 tools/linkgate438.py $b $b > work/lk_${b}_final.out 2>&1
  python3 tools/linkv481.py $b > work/lv_${b}_final.out 2>&1
done
echo done > work/relink_$(echo "$@" | tr ' ' '_').done
