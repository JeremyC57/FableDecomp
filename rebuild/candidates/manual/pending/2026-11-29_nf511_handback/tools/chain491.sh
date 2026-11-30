#!/usr/bin/env bash
# chain491.sh <batch> [cap]: the full gate chain for one self-retype batch, serially (one heavy job): runpair489 (vland HEAD / new) ->
# strictpair485 (r449d) -> gate489 (objgate) -> gchain489 (post census ref_scan491 of work/refscan_<b>_syms.txt, namegate489, pk / link /
# xrcheck, xr2, linkv) -> newname491 -> finalize491. Run lockpre491.sh in an EARLIER call. Launch with nohup; every vland has its own timeout.
: ${S:?}; W=$S/w22/agentNF511; b=$1; cap=${2:-150}; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
timeout 900 python3 tools/gate489.py $b $b > work/og_$b.out 2>&1
bash tools/gchain489.sh $cap $b > work/gchain_$b.log 2>&1
python3 tools/newname491.py $b > work/nn_$b.out 2>&1
echo done > work/chain_$b.done
