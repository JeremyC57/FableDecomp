#!/bin/bash
# passed.sh KIT TREE: after GATES_PASS: Gate line in the README, gate log into the kit, tree clean, run folders gone
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1 T=$2; grep -q "KIT_${N}_GATES_PASS" $L/$N.land_check.log || { echo "no pass"; exit 1; }
# main, 2026-12-27: the gate's own list of outside copies goes into the kit whenever step 6b lists one; without it the store tool stops
n=$(sed -n 's/.*, \([0-9]*\) pre-existing outside copies listed.*/\1/p' $L/$N.land_check.log | tail -n1); o=$L/run_$N/OUTSIDE_COPIES.txt
if [ -z "$n" ]; then echo "PASSED STOP: the gate log has no new-self line"; exit 1; elif [ "$n" != 0 ]; then [ -s $o ] && [ "$(grep -c '^OUTSIDE' $o)" = "$n" ] || { echo "PASSED STOP: step 6b lists $n copies, $o has $(grep -c '^OUTSIDE' $o 2>/dev/null)"; exit 1; }; cp $o $KITS/$N/logs/OUTSIDE_COPIES.txt; echo "OUTSIDE_COPIES.txt: $n lines into the kit"; fi
B=$(cut -c1-10 $KITS/$N/logs/GATED_AT.txt); H=$(bash $L/t/stagesha.sh $N | tail -1 | grep -oE "[0-9a-f]{40}")
grep -q "^\*\*Gate\.\*\*" $L/k/$N.README.md || python3 - $L/k/$N.README.md $B $H <<'E'
import sys
p,b,h=sys.argv[1:]; x=open(p).read(); assert x.count('\n## Landing')==1; open(p,'w').write(x.replace('\n## Landing','\n**Gate.** The full gate passed on FullDecomp-C %s; stage sha %s.\n\n## Landing'%(b,h)))
E
cp $L/k/$N.README.md $KITS/$N/README.md; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log; bash $L/t/cleanlogs.sh $N; grep "Gate\.\*\*" $KITS/$N/README.md; (cd $T; git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git status --short | head -3; git log --oneline -1)
bash $L/t/kitlogs.sh $N || echo "PASSED STOP: kitlogs"
