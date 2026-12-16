#!/bin/bash
# rebuild P4B_EP8 + P4B_EP8a at the worktree tip (worktree reset first)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b6
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b6 W=$S/wt_p4b6
P=$S/p4b/ep8; rm -rf $S/p4b/kits/P4B_EP8 $S/p4b/kits/P4B_EP8a
for K in P4B_EP8 P4B_EP8a; do X=""; [ $K = P4B_EP8a ] && X=1; EP_STAGE_DW=$X EP_SCREEN=$P/SCREEN8.tsv EP_PRECHECK=$P/PRECHECK8.tsv python3 -I $S/p4b/ep6/ep_build6.py $K $P/ep8.txt | grep pairs; done
python3 $P/merge8.py; for K in P4B_EP8 P4B_EP8a; do cp $P/T3_ADD.tsv $S/p4b/kits/$K/; done; cp $P/EXPECTED_MOVES.tsv $S/p4b/kits/P4B_EP8/; git log --oneline -1
