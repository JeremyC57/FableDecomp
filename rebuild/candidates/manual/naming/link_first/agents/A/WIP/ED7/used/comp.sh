#!/bin/bash
# comp.sh : compiles the rows of $L/w/used/rows at the head, 25 at a time; a row whose object exists is skipped (restartable); jobs from ED7.env, read anew for every 25
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
. $S/lanes/ED7.env; cd $W; D=$L/w/used
while :; do . $S/lanes/ED7.env
 [ "$(git rev-parse HEAD)" = "$(cat $D/HEAD)" ] && [ -z "$(git status --porcelain -- rebuild)" ] || { echo "STOP: the tree is not the clean commit of $D/HEAD"; exit 1; }
 R=$(for a in $(cat $D/rows); do [ -s $D/obj/$a.obj ] || grep -qx $a $D/failed 2>/dev/null || echo $a; done | head -25); [ -z "$R" ] && break
 python3 -c "
import sys,os; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
b=comp(None,sys.argv[1:],L7+'w/used/obj')
for a in sys.argv[1:]:
    if not os.path.exists(L7+'w/used/obj/%s.obj'%a): open(L7+'w/used/failed','a').write(a+'\n')" $R; echo "$(ls $D/obj | wc -l) objects $(date +%H:%M:%S)"; done; echo "COMP END"
