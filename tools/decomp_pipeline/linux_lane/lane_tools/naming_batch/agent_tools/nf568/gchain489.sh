#!/usr/bin/env bash
# gchain489.sh <cap> <batch...>: per batch, serially: compiled census (ref_scan489, R487-2 rule, symbol cache) -> name_gate (namegate489,
# new row v NEW self) -> pk / link / xrcheck (gates481) -> xr2_438 -> linkv481. objgate (gate489) is run separately (no compile).
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; cap=$1; shift
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
for b in "$@"; do
  ( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 7200 python3 -u $W/tools/ref_scan491.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap $cap > $W/work/rs_$b.log 2>&1 )
  cd $W
  timeout 2400 python3 tools/namegate489.py $b > work/ng_$b.out 2>&1
  bash tools/gates481.sh $b
  python3 tools/xr2_438.py $b > work/xr2_$b.out 2>&1
  python3 tools/linkv481.py $b > work/lv_$b.out 2>&1
  mkdir -p batches/$b/evidence; cp work/rs_$b/REFS.tsv batches/$b/evidence/REFS.tsv 2>/dev/null
  echo done > work/gchain_$b.done
done
