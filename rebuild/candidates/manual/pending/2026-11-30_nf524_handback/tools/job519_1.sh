#!/usr/bin/env bash
# job519_1.sh: post-HP25 serial job: B1 chain, A1 chain rerun, A1 emitter / link-set census recompile (tc_cen2A1). One heavy job at a time.
: ${S:?}; W=$S/w22/agentNF524; cd $W
bash tools/chain511.sh B1 > work/chain_B1.out 2>&1
bash tools/chain511.sh A1 > work/chain_A1r.out 2>&1
bash tools/cen519.sh cen2A1 $W/work/cen2_A1_addrs.txt > work/cen2A1.out 2>&1
echo done > work/job519_1.done
