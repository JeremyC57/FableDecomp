#!/bin/bash
# build11.sh : P4B_R7FIX at the tip: reset, prep (clean tree), apply edits.patch, build --headers --hand (tip respell_batch). Log build.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; D=$S/p4b/r7fix11; cd $S/wt_p4b11
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b11 W=$S/wt_p4b11; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=$D/rb/respell_batch_b.py
rm -rf $D/out; python3 $RB prep $D/R7FIX.tsv $D/out 2>&1 | tail -3
git apply $D/edits.patch || { echo APPLY_FAIL; exit 1; }
nice -n 5 python3 $RB build $D/R7FIX.tsv $D/out --headers --hand $D/HAND.tsv --kit-id P4B_R7FIX 2>&1 | tail -15
git status --short | wc -l; echo BUILD_END
