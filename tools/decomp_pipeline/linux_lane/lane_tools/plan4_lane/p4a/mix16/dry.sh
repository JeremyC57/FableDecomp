#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env16.sh; export S
echo FABLE_ROOT=$FABLE_ROOT; echo GATED_AT=$(git rev-parse --short=10 HEAD)
export DRYREC="$(cat $S/p4a/mix16/cfg/rows.txt | tr '\n' ' ') 00905fd0 00454cfa"
bash $S/p4a/dry/dry_check.sh $FABLE_ROOT/rebuild/candidates/manual/pending/2026-12-15_plan3/$1 $2
