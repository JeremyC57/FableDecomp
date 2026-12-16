#!/bin/bash
# build9.sh : P4B_STL2 flow at the tip (reset, prep --auto, assemble ports + tests, build) with the lane respell_batch copy
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b9
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b9 W=$S/wt_p4b9; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
D=$S/p4b/stl2; rm -rf $D/out
python3 $D/rb/respell_batch_b.py prep $D/STL2.tsv $D/out --auto 2>&1 | tail -3
python3 $D/assemble9.py || exit 1
nice -n 5 python3 $D/rb/respell_batch_b.py build $D/STL2.tsv $D/out --kit-id P4B_STL2 > $D/build.log 2>&1; tail -6 $D/build.log
git status --short | wc -l
