#!/usr/bin/env bash
# chainB2_505.sh: NF506 item 2 (batch B2, the 0x013CA818 binders), serially: runpair489 -> strictpair485 -> gate489 (objgate under the
# Instance -> PClass rename) -> gchain489 (name_gate, pk, link, xrcheck; the identifier census is replaced by the scoped tcensus b2) ->
# rgate504 (callee differential + absolute, table re-derivation, definers + planted control). Locks + prechecks in an EARLIER call.
: ${S:?}; W=$S/w22/agentNF523; b=B2; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
timeout 900 python3 tools/gate489.py $b $b > work/og_$b.out 2>&1
: > work/refscan_${b}_syms.txt
bash tools/gchain489.sh 150 $b > work/gchain_$b.log 2>&1
timeout 900 python3 tools/rgate504.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
echo done > work/chain_$b.done
