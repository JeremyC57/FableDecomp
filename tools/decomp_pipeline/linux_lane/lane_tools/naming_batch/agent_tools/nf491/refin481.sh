#!/usr/bin/env bash
# refin481.sh <batch>: redo the light tail of master481 on a batch whose gates already ran (no compiles): fold the hold split back,
# xrcheck438 + xr2_438 on the whole batch, tablefix481 -> finalize481 -> tablefix481, UNITS.tsv. Needs the work/wd_<b>{h,n} objects.
: ${S:?}; W=$S/w22/agentNF491; b=$1; cd $W
python3 tools/finalize481.py $b --fold-only
python3 tools/linkv481.py $b > work/lv_$b.out 2>&1
timeout 900 python3 tools/xrcheck438.py $b > work/xr_$b.out 2>&1
python3 tools/xr2_438.py $b > work/xr2_$b.out 2>&1
python3 tools/tablefix481.py work/rs_$b $b > work/tf1_$b.out 2>&1
python3 tools/finalize481.py $b > work/fin_$b.out 2>&1
python3 tools/tablefix481.py work/rs_$b $b > work/tf2_$b.out 2>&1
(printf 'address\tunit\n'; for a in $(cat batches/$b/rows.txt); do printf '%s\t%s\n' $a $a; done) > batches/$b/UNITS.tsv
echo done > work/refin_$b.done
