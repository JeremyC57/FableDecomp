#!/bin/bash
# passed.sh KIT TREE: after GATES_PASS: Gate line in the README, gate log into the kit, tree clean, run folders gone
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1 T=$2; grep -q "KIT_${N}_GATES_PASS" $L/$N.land_check.log || { echo "no pass"; exit 1; }
B=$(cut -c1-10 $KITS/$N/logs/GATED_AT.txt); H=$(bash $L/t/stagesha.sh $N | tail -1 | grep -oE "[0-9a-f]{40}")
grep -q "^\*\*Gate\.\*\*" $L/k/$N.README.md || python3 - $L/k/$N.README.md $B $H <<'E'
import sys
p,b,h=sys.argv[1:]; x=open(p).read(); assert x.count('\n## Landing')==1; open(p,'w').write(x.replace('\n## Landing','\n**Gate.** The full gate passed on FullDecomp-C %s; stage sha %s.\n\n## Landing'%(b,h)))
E
cp $L/k/$N.README.md $KITS/$N/README.md; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log; bash $L/t/cleanlogs.sh $N; grep "Gate\.\*\*" $KITS/$N/README.md; (cd $T; git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git status --short | head -3; git log --oneline -1)
