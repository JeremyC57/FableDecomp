#!/usr/bin/env bash
# chainD_506.sh <b>: NF506 item 2 datum-binder unit chain (chainB2_505 parameterized), serially: runpair489 -> strictpair485 -> gate489
# (objgate under the Instance -> PClass rename) -> gchain505 (name_gate, pk, link, xrcheck; the identifier census is the separate
# unscoped tcensus) -> rgate504. Locks + prechecks in an EARLIER call.
: ${S:?}; W=$S/w22/agentNF511; b=$1; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
timeout 900 python3 tools/gate505.py $b $b > work/og_$b.out 2>&1
: > work/refscan_${b}_syms.txt
bash tools/gchain505.sh 150 $b > work/gchain_$b.log 2>&1
timeout 900 python3 tools/rgate504.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
echo done > work/chain_$b.done
