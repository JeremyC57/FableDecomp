#!/bin/bash
# rest.sh <run>...: ppcheck, vtgate2 + vtmi (new v HEAD objects), per run; waits while LANDING_IN_PROGRESS exists
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; export W
for r in "$@"; do while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  R=$A/runs/$r; K=$A/runwork/${r}_work
  bash $A/gen/ppcheck.sh $R > $R/evidence/PPCHECK.txt 2>&1
  for a in $(cat $R/rows.txt); do for v in new head; do o=$(find $K/lvw_${v}_ns -name "$a.obj"|head -1)
    g=$(cd $W && python3 $A/gen/vtgate2.py $o 2>&1 | tail -1); m=$(cd $W && python3 $A/gen/vtmi.py $o 2>&1 | tail -1)
    echo "$a $v vtgate2: $g vtmi: $m"; done; done > $R/evidence/VTGATE2.txt 2>&1
  echo "$r: ppcheck $(grep -c '^same' $R/evidence/PPCHECK.txt) same / $(grep -c '^DIFF' $R/evidence/PPCHECK.txt) DIFF"; cat $R/evidence/VTGATE2.txt
done
