#!/usr/bin/env bash
# recensus481.sh <batch...>: rerun the compiled census (ref_scan, round-2 scope-token candidates; cached objects reused) into
# work/rs_<b> and redo the light tail (refin481.sh). For batches gated before the narrower census: TOO_MANY lines can resolve.
: ${S:?}; W=$S/w22/agentNF514
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
for b in "$@"; do
  python3 /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $W/work/rs_$b > /dev/null
  ( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 3600 python3 -u $W/tools/ref_scan.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap 120 > $W/work/rs_$b.log 2>&1 )
  cd $W && bash tools/refin481.sh $b
  cp work/rs_$b/REFS.tsv batches/$b/evidence/REFS.tsv 2>/dev/null
  echo done > work/recensus_$b.done
done
