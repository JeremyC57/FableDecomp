#!/usr/bin/env bash
# chainD8S_509.sh <b> <ctl>: NF510 item 2 gate chain for the destructor Option S unit, serially (one heavy job), FABLE_HDR_OVERLAY=$OVL_INC
# exported for every step (the thin row includes the batch owner from the overlay tree): runpair489 (vland HEAD / new) -> embren505 ->
# strictpair485 (r449d) -> strict-leaf vland of the new payload (LANDVERIFY_STRICT_LEAF=1) -> gate505 (objgate under the rename set) ->
# layout505 (R484-1) -> leafraw506 -> gchain505 (census of old / new ??1, name_gate, pk_all --leaf, link, xrcheck) -> newname491 ->
# rgate507 -> runpair489 of the probe control batch <ctl> (the class's slot-1 override dropped). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF525; b=$1; ctl=$2; cd $W; export FABLE_HDR_OVERLAY=${OVL_INC:?}; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1
python3 tools/embren505.py $b > work/emb_$b.out 2>&1
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
( cd work/rsroot; python3 $CLEAN $W $W/work/wdl_$b > /dev/null
  timeout 900 env FABLE_ROOT=$W/work/rsroot LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$W/work/wdl_$b python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $W/work/p_${b}n/payload.json $W/work/p_${b}n/oracle.tsv --recheck-landed > $W/work/strictleaf_${b}n.log 2>&1 )
timeout 900 python3 tools/gate505.py $b $b > work/og_$b.out 2>&1
timeout 900 python3 tools/layout505.py $b > work/lay_$b.out 2>&1
python3 tools/leafraw506.py $b > work/leafraw_$b.out 2>&1
bash tools/gchain505.sh 150 $b > work/gchain_$b.log 2>&1
python3 tools/newname491.py $b > work/nn_$b.out 2>&1
timeout 900 python3 tools/rgate507.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
bash tools/runpair489.sh $ctl > work/runpair_$ctl.out 2>&1
echo done > work/chain_$b.done
