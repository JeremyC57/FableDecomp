#!/usr/bin/env bash
# master485.sh <batch> <cap>: master481 without the vland pair (runpair481 + strictpair485 are run first, separately): compiled census
# (ref_scan, scope-token candidates, symbol cache) -> objgate (gate438) -> name_gate (namegate438) -> pk / definers / link / xrcheck
# (gates481) -> xr2_438 -> linkv481 -> tablefix481 -> finalize481 -> tablefix481 -> UNITS.tsv. Serial; launch once with nohup.
: ${S:?}; W=$S/w22/agentNF510; b=$1; cap=${2:-120}
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 7200 python3 -u $W/tools/ref_scan.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap $cap > $W/work/rs_$b.log 2>&1 )
cd $W
python3 tools/gate438.py $b $b > work/og_$b.out 2>&1
timeout 2400 python3 tools/namegate438.py $b > work/ng_$b.out 2>&1
bash tools/gates481.sh $b
python3 tools/xr2_438.py $b > work/xr2_$b.out 2>&1
python3 tools/linkv481.py $b > work/lv_$b.out 2>&1
python3 tools/tablefix481.py work/rs_$b $b > work/tf1_$b.out 2>&1
python3 tools/finalize481.py $b > work/fin_$b.out 2>&1
python3 tools/tablefix481.py work/rs_$b $b > work/tf2_$b.out 2>&1
mkdir -p batches/$b/evidence; cp work/rs_$b/REFS.tsv batches/$b/evidence/REFS.tsv 2>/dev/null
(printf 'address\tunit\n'; for a in $(cat batches/$b/rows.txt); do printf '%s\t%s\n' $a $a; done) > batches/$b/UNITS.tsv
echo done > work/master_$b.done
