#!/bin/bash
# gates.sh <run>: pk_all (pkrun), vtgate2 on the row objects, trksim2 (HEAD rec first if missing), no-claim land_check pre
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R)
bash $A/tools/pkrun.sh $A/lvw_$n $R/SELF_SYMBOLS.tsv $R/PK_post.tsv > $R/logs/pk.txt 2>&1; echo "pk done" >> $R/logs/gates.done
objs=$(for a in $(cat $R/rows.txt); do find $A/lvw_$n -name "$a.obj"; done)
python3 $S/w23/tools/vtgate2.py $objs > $R/logs/vtgate2.txt 2>&1; echo "vtgate2 $(tail -1 $R/logs/vtgate2.txt)" >> $R/logs/gates.done
[ -f $A/trk/rec.json ] || bash $A/tools/headrec.sh > /dev/null 2>&1
bash $A/tools/trksim2.sh $R > $R/logs/trksim2.txt 2>&1; echo "trksim2 done" >> $R/logs/gates.done
bash $A/tools/lcnc.sh $R >> $R/logs/gates.done 2>&1
echo ALLDONE >> $R/logs/gates.done
