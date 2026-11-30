#!/usr/bin/env bash
# queue1_508.sh: NF508 serial heavy jobs: the gate chains for TAV (the tavern unit) and V6 (V5_hold rerun), one at a time.
: ${S:?}; W=$S/w22/agentNF523; cd $W; export S PYTHONDONTWRITEBYTECODE=1
for b in ${Q_BATCHES:-TAV V6}; do bash tools/chain508.sh $b 300 > work/chain_$b.out 2>&1; done
echo done > work/queue1.done
