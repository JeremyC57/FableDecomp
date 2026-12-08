#!/bin/bash
# runall.sh <run> <reason>: grade new payload (strict) -> logs/vland_s1.log, wsweep, then finish (mkres, pk, vtgate2, relocs, trksim2, land_check pre) and hdrall
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); export HOVL=$R/HEADERS; [ -d $R/HEADERS ] || export HOVL=$A/emptyovl
[ -f $R/TABLE_CHANGES.tsv ] || echo -e "action\tsymbol\ttarget\twitness\tnote" > $R/TABLE_CHANGES.tsv
bash $A/tools/gradeRunNew.sh $R; rm -rf $A/lvw_${n}_s1; mv $A/lvw_$n $A/lvw_${n}_s1; cp $A/work/$n/vland_new.log $R/logs/vland_s1.log
python3 $A/tools/wsweep.py $R $A/lvw_${n}_s1 > $R/logs/wsweep.txt 2>&1
[ -n "$NOFINISH" ] && exit 0
bash $A/tools/finish.sh $R s1 "$2"
[ -d $R/HEADERS ] && bash $A/tools/hdrall.sh $R
echo RUNALL_DONE
