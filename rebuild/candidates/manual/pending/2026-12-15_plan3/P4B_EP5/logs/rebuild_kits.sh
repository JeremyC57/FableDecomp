#!/bin/bash
# rebuild P4B_EP5 and its measurement copy P4B_EP5a at the worktree's tip (worktree must be clean)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b W=$S/wt_p4b
rm -rf $S/p4b/kits/P4B_EP5 $S/p4b/kits/P4B_EP5a
EP_SCREEN=$S/p4b/ep5/SCREEN11.tsv EP_PRECHECK=$S/p4b/ep5/PRECHECK11.tsv python3 -I $S/p4b/ep3/ep_build3.py P4B_EP5 $S/p4b/ep5/ep5_11.txt | head -1
EP_STAGE_DW=1 EP_SCREEN=$S/p4b/ep5/SCREEN11.tsv EP_PRECHECK=$S/p4b/ep5/PRECHECK11.tsv python3 -I $S/p4b/ep3/ep_build3.py P4B_EP5a $S/p4b/ep5/ep5_11.txt | head -1
python3 $S/p4b/ep5/merge.py
for K in P4B_EP5 P4B_EP5a; do cp $S/p4b/ep5/T3_ADD.tsv $S/p4b/ep5/RESIDUAL_OK.tsv $S/p4b/kits/$K/; done
cp $S/p4b/ep5/EXPECTED_MOVES.tsv $S/p4b/kits/P4B_EP5/
