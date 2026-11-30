#!/usr/bin/env bash
# chainS511.sh (NF515: chainF2_510 with the overlay ONLY on the new-side vland / strict / strict-leaf runs (F510-2): runpair511, strictpair511;
# the census, link and gate steps see no overlay; objects are read from work/wd_<b>{h,n}).
# chainF2_510.sh (NF510: runpair510; was chainF2_509, NF510: chainF2_506 with FABLE_HDR_OVERLAY=$OVL_INC exported for every step, so a thin row includes the batch owner edit from the overlay tree; OVL_INC=<dir>/include with <dir>/src/compiled/<owner Source>)
# chainF2_506.sh <b>: NF506 item 3 Option S thin-row chain (R505-4), serially: runpair489 (vland HEAD self row / new thin row) ->
# strictpair485 (r449d) -> a strict-leaf vland of the new payload (LANDVERIFY_STRICT_LEAF=1: the thin row grades its own Leaf) ->
# leafraw506 (HEAD self leaf section v the thin object's new-leaf section, renames applied) -> gchain505 (census of the old / new
# spellings, name_gate, pk, link, xrcheck) -> rgate504. objgate is not the gate (R503-1: the thin object is the whole owner TU).
: ${S:?}; W=$S/w22/agentNF515; b=$1; cd $W; export OVL_INC=${OVL_INC:?}; unset FABLE_HDR_OVERLAY; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair511.sh $b > work/runpair_$b.out 2>&1
bash tools/strictpair511.sh $b > work/strict_$b.out 2>&1
( cd work/rsroot; python3 $CLEAN $W $W/work/wdl_$b > /dev/null
  timeout 900 env FABLE_HDR_OVERLAY=$OVL_INC FABLE_ROOT=$W/work/rsroot LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$W/work/wdl_$b python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $W/work/p_${b}n/payload.json $W/work/p_${b}n/oracle.tsv --recheck-landed > $W/work/strictleaf_${b}n.log 2>&1 )
python3 tools/leafraw506.py $b > work/leafraw_$b.out 2>&1
bash tools/gchain505.sh 150 $b > work/gchain_$b.log 2>&1
timeout 900 python3 tools/rgate504.py $b work/wd_${b}h work/wd_${b}n work/trk_base0/rec.json > work/rg_$b.out 2>&1
echo done > work/chain_$b.done
