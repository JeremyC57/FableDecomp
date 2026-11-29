#!/usr/bin/env bash
# chain487.sh <batch> <cap>: strictpair485 -> strictpull487 (flips held, census list rebuilt) -> master485. Serial; launch with nohup.
: ${S:?}; W=$S/w22/agentNF509; b=$1; cap=${2:-150}; cd $W
bash tools/strictpair485.sh $b > work/strict_$b.out 2>&1
python3 tools/strictpull487.py $b > work/strictpull_$b.out 2>&1
bash tools/master485.sh $b $cap > work/master_$b.log 2>&1
echo done > work/chain_$b.done
