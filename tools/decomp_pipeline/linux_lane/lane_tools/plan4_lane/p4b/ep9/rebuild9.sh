#!/bin/bash
# rebuild P4B_EP9 at the worktree tip (worktree reset first): 3 pairs (ep_build9 = ep_build7 minus the initializer-includer skip) + merge9 (GScratchBuffer respell)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b7
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b7 W=$S/wt_p4b7
P=$S/p4b/ep9; rm -rf $S/p4b/kits/P4B_EP9
EP_SCREEN=$P/SCREEN9.tsv EP_PRECHECK=$P/PRECHECK9.tsv python3 -I $P/ep_build9.py P4B_EP9 $P/ep9.txt | grep pairs
python3 -I $P/merge9.py
for f in T3_ADD.tsv EXPECTED_MOVES.tsv; do [ -f $P/$f ] && cp $P/$f $S/p4b/kits/P4B_EP9/; done
git log --oneline -1
cp $P/README.md $S/p4b/kits/P4B_EP9/
