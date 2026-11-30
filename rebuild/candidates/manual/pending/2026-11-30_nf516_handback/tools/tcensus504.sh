#!/usr/bin/env bash
# tcensus504.sh <tag> <addr...>: census compile (no locks) of exactly the listed landed rows at HEAD (recheck.py payload + vland
# --recheck-landed under timeout 900, from work/rsroot), then per object every symbol-table line naming the symbols in work/tc_<tag>.syms
# (objdump -t: section number 0 = UNDEF reference, else a definition). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF516; t=$1; shift; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools; P=$W/work/tc_$t
python3 $CLEAN $W $P > /dev/null; mkdir -p $P
python3 $LT/recheck.py $P "$@" > $P/recheck.log 2>&1
timeout 900 env LANDVERIFY_WORK=$P/wd python3 -u $LT/vland.py $P/payload.json $P/oracle.tsv --recheck-landed > $P/vland.log 2>&1
for a in "$@"; do o=$(ls $P/wd/${a:0:2}/${a:2:2}/$a/$a.obj 2>/dev/null); if [ -z "$o" ]; then echo "$a NO_OBJ"; continue; fi
  while read -r s; do objdump -t $o | grep -F -- "$s" | awk -v a=$a '{sec=$0; sub(/.*\(sec +/,"",sec); sub(/\).*/,"",sec); print a"\tsec="sec"\t"$NF}'; done < $W/work/tc_$t.syms
done > $P/HITS.tsv
echo done > $P/done
