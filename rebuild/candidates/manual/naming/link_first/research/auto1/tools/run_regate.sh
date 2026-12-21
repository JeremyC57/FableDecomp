#!/bin/bash
# AUTO1: rebuild + gate P2, then rebuild + gate P1 (after gate_a2's first gates), each with drop-and-regate (gate_a3.sh)
cd /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1
bash tools/chain_a1.sh AUTO1_TINST_P2 work/pid3c.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot2_only.txt > work/chain_P2r.log 2>&1
grep -q CHAIN_BUILT work/chain_P2r.log && bash tools/gate_a3.sh AUTO1_TINST_P2 work/pid3c.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot2_only.txt
bash tools/chain_a1.sh AUTO1_TINST_P1 work/pid3.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot1_only.txt > work/chain_P1r.log 2>&1
grep -q CHAIN_BUILT work/chain_P1r.log && bash tools/gate_a3.sh AUTO1_TINST_P1 work/pid3.jsonl /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/pilot1_only.txt
echo RUN_REGATE_DONE >> work/gate_summary.txt
