#!/bin/bash
# chain.sh LOG KIT: when LOG shows the end of the running gate and full.sh of it is gone, start full.sh KIT
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
until grep -qE "GATES_PASS|CHAIN_STOP" $1 && ! pgrep -f "$L/t/full.sh" >/dev/null; do sleep 5; done
cd $W; git checkout -q -- .; rm -f ghidra_out/labels_kits_C_*.tsv; git status --porcelain; bash $L/t/full.sh $2
