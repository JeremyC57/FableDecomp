#!/bin/bash
# chk5.sh KIT: the checks before a sha that after.sh does not run
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; K=$1; export S; cd $S/wt_coord
echo "head $(git rev-parse --short HEAD)"; echo "== hdreq"; nice python3 $S/research/hdreq.py $K 2>&1 | tail -4 | cut -c1-300
echo "== catmod"; python3 $S/research/catmod.py $K 2>&1 | tail -4 | cut -c1-300
echo "== pairchk"; python3 $S/research/pairchk.py $S/codex_review/kits/$K 2>&1 | tail -3 | cut -c1-300
echo "== stagecheck"; nice bash $S/research/stagecheck.sh $K 2 2>&1 | tail -12 | cut -c1-300
echo CHK5DONE $K
