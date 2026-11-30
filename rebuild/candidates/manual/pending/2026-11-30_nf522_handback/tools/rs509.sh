#!/usr/bin/env bash
# rs509.sh <b> [cap]: gchain505's census step alone (ref_scan505 from work/rsroot over work/refscan_<b>_syms.txt), REFS.tsv copied to the batch.
: ${S:?}; W=$S/w22/agentNF522; b=$1; cap=${2:-150}
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot python3 -u $W/tools/ref_scan505.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap $cap ${CENSUS_FLAGS:-} > $W/work/rs_$b.log 2>&1 )
cp $W/work/rs_$b/REFS.tsv $W/batches/$b/evidence/REFS.tsv 2>/dev/null
echo done > $W/work/rs509_$b.done
