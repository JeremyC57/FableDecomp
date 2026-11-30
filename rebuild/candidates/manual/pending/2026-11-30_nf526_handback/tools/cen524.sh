#!/usr/bin/env bash
# cen524.sh <b> [cap]: the gchain505 census step alone (ref_scan505 over work/refscan_<b>_syms.txt), env sourced. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF526; b=$1; cap=${2:-150}
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 $CLEAN $W $W/work/rs_$b > /dev/null 2>&1
( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 900 python3 -u $W/tools/ref_scan505.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap $cap > $W/work/rs_$b.log 2>&1 )
mkdir -p $W/batches/$b/evidence; cp $W/work/rs_$b/REFS.tsv $W/batches/$b/evidence/REFS.tsv 2>/dev/null
echo done > $W/work/cen_$b.done
