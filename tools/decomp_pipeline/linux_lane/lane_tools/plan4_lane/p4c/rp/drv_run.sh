#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c1 W=$S/wt_p4c1; cd $FABLE_ROOT
echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
for w in 0 1; do CENSUS_TAG=p4c- python3 /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/drv.py $w 2 /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/recompute.txt > /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/census/logs/p4c-$w.out 2>&1 & done; wait
ls /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/census/cache | wc -l
