#!/usr/bin/env bash
# pairchain489.sh <batch...>: runpair489 (runpair481 with timeout 900 per vland) then strictpair485, per batch, serially. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF510; cd $W
for b in "$@"; do bash tools/runpair489.sh $b > work/runpair_$b.out 2>&1; bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1; done
echo done > work/pairchain_$(echo "$@" | tr ' ' '_').done
