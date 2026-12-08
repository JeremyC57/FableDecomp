#!/bin/bash
# gb.sh <batch> <oracle>: payload from src/, vland strict (overlay HOVL or emptyovl), vtgate2 on the row objects
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
B=$1; O=$2; n=$(basename $B); python3 $A/tools/mkpay2.py $B; cd $W; rm -rf $A/lvw_$n
FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/emptyovl} LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$n timeout 900 python3 -u $T/vland.py $B/payload.json $O > $B/vland.log 2>&1
grep -E '^[0-9a-f]{8} ' $B/vland.log
objs=$(for a in $(tail -n +2 $B/rows.tsv | cut -f1); do find $A/lvw_$n -name "$a.obj"; done)
python3 $S/w23/tools/vtgate2.py $objs > $B/VTGATE.txt 2>&1; grep -v ' OK ' $B/VTGATE.txt | cut -c1-220 | head -12
