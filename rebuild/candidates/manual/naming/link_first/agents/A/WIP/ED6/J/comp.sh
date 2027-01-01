#!/bin/bash
# comp.sh LIST : compiles the rows of LIST at the head, 25 at a time, into $D/obj; rows with an object are skipped; jobs from env.sh, read anew for every 25; stops under 4.2 GB
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/J/env.sh; cd $W; X=$1
while :; do . $S/keep/ED6/J/env.sh
 [ "$(git rev-parse HEAD)" = "$(cat $D/HEAD)" ] && [ -z "$(git status --porcelain -- rebuild)" ] || { echo "STOP: the tree is not the clean commit of $D/HEAD"; exit 1; }
 [ $(df -m /tmp | tail -1 | awk '{print $4}') -gt 4200 ] || { echo "STOP: disk"; exit 1; }
 R=$(for a in $(cat $X); do [ -s $D/obj/$a.obj ] || grep -qx $a $D/failed 2>/dev/null || echo $a; done | head -25); [ -z "$R" ] && break
 python3 -B -c "
import sys,os; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
b=comp(None,sys.argv[1:],L7+'w/used/obj')
for a in sys.argv[1:]:
    if not os.path.exists(L7+'w/used/obj/%s.obj'%a): open(L7+'w/used/failed','a').write(a+'\n')" $R; echo "$(ls $D/obj | wc -l) objects, jobs $J7, $(date +%H:%M:%S)"; done; echo "COMP END"
