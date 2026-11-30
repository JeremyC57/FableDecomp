#!/usr/bin/env bash
# chainT3_505.sh: NF506 item 3 (batch T3, the 15 anchored thunks as Option S thin rows), serially: tcensus of the 15 owners (compile only,
# their `_$E1` objects + vland reloc identity for einitev505) -> runpair489 (HEAD stand-in thunk rows v the thin rows) -> strictpair485 ->
# gchain489 (name_gate, pk, link, xrcheck) -> rgate504 (absolute reloc identity on the `_$E2` leaves, table re-derivation, definers).
: ${S:?}; W=$S/w22/agentNF527; b=T3; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cut -f1 batches/T3/THIN.tsv | tail -n +2 > work/t3_owners.txt; : > work/tc_t3own.syms
bash tools/tcensus504.sh t3own $(cat work/t3_owners.txt) > work/tc_t3own.out 2>&1
bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
: > work/refscan_${b}_syms.txt
bash tools/gchain489.sh 150 $b > work/gchain_$b.log 2>&1
timeout 900 python3 tools/rgate504.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
python3 tools/t3gate505.py $b work/tc_t3own/wd work/wd_${b}n > work/t3gate_$b.out 2>&1
python3 tools/einitev505.py $b work/tc_t3own/wd work/tc_t3own/vland.log > work/einit_$b.out 2>&1
echo done > work/chain_$b.done
