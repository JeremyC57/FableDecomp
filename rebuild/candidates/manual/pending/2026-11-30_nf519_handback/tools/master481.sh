#!/usr/bin/env bash
# master481.sh <batch...>: per batch, serially (one heavy compile job at a time): the compiled census of the batch's old symbols
# (ref_scan into work/rs_<b>), chain481.sh (vland pair, objgate, name_gate, pk, definers, link, xrcheck), tablefix481 (HOLD lines),
# finalize481 (ACCEPT / HOLD split), tablefix481 again on the ACCEPT rows, UNITS.tsv. Launch once with nohup; check work/master_<b>.done.
: ${S:?}; W=$S/w22/agentNF519
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
for b in "$@"; do
  ( cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 7200 python3 -u $W/tools/ref_scan.py $W/work/rs_$b $W/work/refscan_${b}_syms.txt --cap 120 > $W/work/rs_$b.log 2>&1 )
  cd $W && bash tools/chain481.sh $b
  python3 tools/tablefix481.py work/rs_$b $b > work/tf1_$b.out 2>&1
  python3 tools/finalize481.py $b > work/fin_$b.out 2>&1
  python3 tools/tablefix481.py work/rs_$b $b > work/tf2_$b.out 2>&1
  mkdir -p batches/$b/evidence; cp work/rs_$b/REFS.tsv batches/$b/evidence/REFS.tsv 2>/dev/null
  (printf 'address\tunit\n'; for a in $(cat batches/$b/rows.txt); do printf '%s\t%s\n' $a $a; done) > batches/$b/UNITS.tsv
  echo done > work/master_$b.done
done
