#!/usr/bin/env bash
# vtchain500.sh <b>: the vtunit gate chain, serially (one heavy job): vtunit500 grade -> census500 compile -> ng500 -> analyze steps ->
# tracker dry run. Precheck + locks in an EARLIER call. Launch with nohup; every vland carries its own timeout 900.
: ${S:?}; W=$S/w22/agentNF505; b=$1; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
python3 tools/vtunit500.py grade $b > work/vt_$b/grade.out 2>&1
python3 tools/census500.py $b compile > work/vt_$b/census.out 2>&1
bash tools/ng500.sh $b > work/vt_$b/ng.out 2>&1
TRK_REC=${TRK_REC:-$W/work/trk_pre/rec.json} python3 tools/vtunit500.py analyze $b > work/vt_$b/analyze.out 2>&1
python3 tools/census500.py $b analyze > work/vt_$b/census_an.out 2>&1
bash tracker/trackdry500.sh $b > work/trackdry_$b.out 2>&1
echo done > work/vt_$b/chain.done
