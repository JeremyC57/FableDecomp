#!/usr/bin/env bash
# regrade514.sh: after HEAD 1cabb4ab73 (r449d NPlayerGui mapping), the strict pairs of C1 and D1 regraded on both sides, then D1's new
# payload under LANDVERIFY_STRICT_LEAF=1 (the row's own Leaf graded, not the largest function). Serial; each vland under timeout 900.
: ${S:?}; W=$S/w22/agentNF522; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
bash $W/tools/strictpair485.sh C1; bash $W/tools/strictpair485.sh D1
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
for k in h n; do python3 $CLEAN $W $W/work/wdl_D1 > /dev/null
  timeout 900 env LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$W/work/wdl_D1 python3 -u $LT/vland.py $W/work/p_D1${k}/payload.json $W/work/p_D1${k}/oracle.tsv --recheck-landed > $W/work/strictleaf_D1${k}.log 2>&1; done
python3 $CLEAN $W $W/work/wdl_D1 > /dev/null
echo done > $W/work/regrade514.done
