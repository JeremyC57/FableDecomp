#!/usr/bin/env bash
# slots524.sh <tag> <list>: HP26's slot reader (repo witness501s.py, RV_A=$W/rv) on fresh HEAD compiles of the vftable emitters in <list>
# (compile-only, no lock), then derive against the tracker rec dump. Serial; launch with nohup.
: ${S:?}; W=$S/w22/agentNF530; t=$1; l=$2; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1 RV_A=$W/rv W501_OWNER=NF530 W501_COMPILE_ONLY=1; mkdir -p $W/rv
L=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py
timeout 900 python3 $L pre $t $l > $W/work/slots_${t}_pre.log 2>&1
for a in $(cat $l); do timeout 900 python3 $L one $t $a > $W/work/slots_${t}_$a.log 2>&1; done
timeout 900 python3 $L derive $t $W/work/trk_base0/rec.json --out $W/work/slots_${t}_derive > $W/work/slots_${t}_derive.log 2>&1
echo done > $W/work/slots_$t.done
