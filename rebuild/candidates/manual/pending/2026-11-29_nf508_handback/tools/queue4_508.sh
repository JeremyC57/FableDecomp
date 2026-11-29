#!/usr/bin/env bash
# queue4_508.sh: NF508 serial heavy jobs: P4 (item 2 datum binder, chainD_506) then D8 (item 3 destructor pilot, chain508).
: ${S:?}; W=$S/w22/agentNF508; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/chainD_506.sh P4 > work/chain_P4.out 2>&1
bash tools/chain508.sh D8 300 > work/chain_D8.out 2>&1
echo done > work/queue4.done
