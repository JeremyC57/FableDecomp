#!/bin/bash
# rebuild P4B_EP6 + P4B_EP6a at the worktree tip (worktree reset first)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b3
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b3 W=$S/wt_p4b3
rm -rf $S/p4b/kits/P4B_EP6 $S/p4b/kits/P4B_EP6a
for K in P4B_EP6 P4B_EP6a; do X=""; [ $K = P4B_EP6a ] && X=1; EP_STAGE_DW=$X EP_SCREEN=$S/p4b/ep6/SCREEN6n.tsv EP_PRECHECK=$S/p4b/ep6/PRECHECK7b.tsv python3 -I $S/p4b/ep6/ep_build6.py $K $S/p4b/ep6/ep6_7.txt | grep pairs; done
python3 $S/p4b/ep6/merge6.py; git log --oneline -1
