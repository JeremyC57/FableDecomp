#!/bin/bash
# AUTO1: P2 rebuild (17 rows) + gate (gate_a3.sh: drop-and-regate, at most 3 more gates), then P1 gate (built 23 rows), freeing gate dirs between
cd /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1
bash tools/chain_a1.sh AUTO1_TINST_P2 work/pid3c.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot2_only.txt > work/chain_P2r2.log 2>&1
grep -q CHAIN_BUILT work/chain_P2r2.log && bash tools/gate_a3.sh AUTO1_TINST_P2 work/pid3c.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot2_only.txt
rm -rf p5/gate/AUTO1_TINST_P2 kits_in/AUTO1_TINST_P2/_work
bash tools/gate_a3.sh AUTO1_TINST_P1 work/pid3.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot1_only.txt
rm -rf p5/gate/AUTO1_TINST_P1 kits_in/AUTO1_TINST_P1/_work
echo RUN_REGATE2_DONE >> work/gate_summary.txt
