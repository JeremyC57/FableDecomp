#!/bin/bash
# finish.sh <run> <tag> <reason>: vland log -> work/<run>/vland_new.log, full new_payload, mkres (RESULTS / SELF_SYMBOLS), post2 (pk, vtgate2, relocs), trksim2, lcnc
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; tag=$2; why=$3; n=$(basename $R)
cp $R/logs/vland_$tag.log $A/work/$n/vland_new.log
python3 $A/tools/newpay.py $R > /dev/null
python3 $A/tools/mkres.py $R "$why"
bash $A/tools/post2.sh $R
bash $A/tools/trksim2.sh $R
bash $A/tools/lcnc.sh $R
python3 $A/tools/wsweep.py $R $A/lvw_${n}_$tag > $R/logs/wsweep.txt 2>&1; tail -2 $R/logs/wsweep.txt   # BEH55
rm -rf $A/lvw_${n}_*
