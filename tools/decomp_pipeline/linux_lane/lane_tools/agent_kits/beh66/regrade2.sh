#!/bin/bash
# regrade2.sh <dir> <overlay> <addrfile>: HEAD sources of the listed rows (recheck.py), graded non-strict --recheck-landed twice, with the
# empty overlay (head) and with <overlay> (new), in chunks of 32; objects kept in <dir>/lvw_{head,new}_<chunk>. cl watchdog 150 s.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
D=$1; O=$2; F=$3; mkdir -p $D; cd $W; rm -f $D/chunk_*; split -l 32 -d $F $D/chunk_
for c in $D/chunk_??; do
  k=$(basename $c); mkdir -p $D/rc_$k; python3 $T/recheck.py $D/rc_$k $(cat $c) > $D/rc_$k.log 2>&1
  for side in head new; do
    while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
    ov=$A/emptyovl; [ $side = new ] && ov=$O
    rm -rf $D/lvw_${side}_$k
    FABLE_ROOT=$W FABLE_HDR_OVERLAY=$ov LANDVERIFY_WORK=$D/lvw_${side}_$k timeout 1500 python3 -u $T/vland.py $D/rc_$k/payload.json $D/rc_$k/oracle.tsv --recheck-landed > $D/vland_${side}_$k.log 2>&1 &
    VP=$!
    while kill -0 $VP 2>/dev/null; do
      for p in $(pgrep -f "$D/lvw_${side}_$k" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $D/watchdog.log; kill $p; fi; done
      sleep 5
    done
    wait $VP; echo "$side $k exit $?" >> $D/grade.done
  done
done
echo ALLDONE >> $D/grade.done
