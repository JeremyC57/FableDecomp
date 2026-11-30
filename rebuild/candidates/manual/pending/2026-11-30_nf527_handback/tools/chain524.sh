#!/usr/bin/env bash
# chain523.sh (NF523: chain511 with runpair523 / strictpair523 / layout523 (overlay on the new side) and the overlay exported to gchain: it only ADDS engine/NPlayerGui_CAutoPickupBar.h, which no HEAD source includes). chain511.sh (NF515: chain508 with runpair510. chain508.sh (NF508: chain505 with rgate507). chain505.sh <batch> [cap]: NF506 gate chain for a virtual-letter batch, serially (one heavy job): runpair489 (vland HEAD / new) ->
# embren505 (the R504-1 generator fix: derived renames of every symbol embedding the self's mangled name) -> strictpair485 (r449d) ->
# gate489 (objgate under the full rename set) -> layout505 (R484-1 clang record layout HEAD v new) -> gchain489 (census, name_gate, pk /
# link / xrcheck, xr2, linkv) -> newname491 -> rgate504 (callee differential + absolute, table re-derivation, ??_7 / ??_G definers with a
# planted control). Run lockpre491.sh in an EARLIER call. Launch with nohup; every vland has its own timeout.
: ${S:?}; W=$S/w22/agentNF527; b=$1; cap=${2:-150}; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
[ -n "${SKIP_RUNPAIR:-}" ] || bash tools/runpair523.sh $b > work/runpair_$b.out 2>&1
python3 tools/embren505.py $b > work/emb_$b.out 2>&1
bash tools/strictpair523.sh $b > work/strict_$b.out 2>&1
timeout 900 python3 tools/gate505.py $b $b > work/og_$b.out 2>&1
OV=""; [ -d $W/HEADERS/rebuild/include ] && OV=$W/HEADERS/rebuild/include
LAYOUT_OV=$OV timeout 900 python3 tools/layout523.py $b > work/lay_$b.out 2>&1
FABLE_HDR_OVERLAY=$OV bash tools/gchain505.sh $cap $b > work/gchain_$b.log 2>&1
python3 tools/newname491.py $b > work/nn_$b.out 2>&1
timeout 900 python3 tools/rgate507.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
echo done > work/chain_$b.done
