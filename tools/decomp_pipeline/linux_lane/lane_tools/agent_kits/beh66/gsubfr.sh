#!/bin/bash
# gsubfr.sh: gsub.sh with FABLE_ROOT=${FR:-$W} (BEH40: a thin ??_G row that includes a ctor ported in the same run grades on a shadow root holding the new ctor)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; tag=$2; sh=$3; shift 3; n=$(basename $R); mkdir -p $R/logs
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
ONLY="$*" python3 $A/tools/newpay.py $R >/dev/null; cp $R/new_payload.json $A/work/$n/pay_$tag.json
rm -rf $A/lvw_${n}_$tag; cd ${FR:-$W}
X=""; [ $sh = 1 ] && X="LANDVERIFY_STRICT_HEADERS=1"
env FABLE_ROOT=${FR:-$W} $X LANDVERIFY_STRICT_LEAF=1 FABLE_HDR_OVERLAY=$R/HEADERS LANDVERIFY_WORK=$A/lvw_${n}_$tag timeout 1800 python3 -u $T/vland.py $A/work/$n/pay_$tag.json $A/work/$n/head/oracle.tsv --recheck-landed > $R/logs/vland_$tag.log 2>&1
grep -E "^[0-9a-f]{8} +[A-Z_]+(\(|  )" $R/logs/vland_$tag.log | grep -v WARN | awk '{print $1,$2,$3}'
