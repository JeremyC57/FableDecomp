#!/bin/bash
# regate.sh <run> <reason>: regrade (strict) + mkres + post2 (pk, vtgate2, relocs) + wsweep + lcnc; keeps EXPECTED_MOVES (cumulative) and hdrcheck logs
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); export HOVL=$R/HEADERS; [ -d $R/HEADERS ] || export HOVL=$A/emptyovl
bash $A/tools/gradeRunNew.sh $R; rm -rf $A/lvw_${n}_s1; mv $A/lvw_$n $A/lvw_${n}_s1; cp $A/work/$n/vland_new.log $R/logs/vland_s1.log
python3 $A/tools/wsweep.py $R $A/lvw_${n}_s1 > $R/logs/wsweep.txt 2>&1
python3 $A/tools/newpay.py $R > /dev/null; python3 $A/tools/mkres.py $R "$2"; bash $A/tools/post2.sh $R > /dev/null 2>&1; bash $A/tools/lcnc.sh $R; rm -rf $A/lvw_${n}_*
