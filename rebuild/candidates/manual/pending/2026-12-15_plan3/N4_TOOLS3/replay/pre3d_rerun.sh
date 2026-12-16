#!/bin/bash
# N4_TOOLS3 test (a): the pre-3d sweep's 361 symbols at f9639fdf2a with the patched orphan_check (live self). Resumable: the shared
# orphan cache keeps every row's symbol list; ORPHAN_CACHE_KEEP=99 so this old-tree run prunes nothing from the shared cache.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null
export FABLE_ROOT=$S/wt_tools2 W=$S/wt_tools2 ORPHAN_JOBS=2 ORPHAN_CACHE_KEEP=99
echo FABLE_ROOT=$FABLE_ROOT; cd $FABLE_ROOT; git reset -q --hard; git clean -fdq rebuild tools ghidra_out; git checkout -q -f --detach f9639fdf2a; git log -1 --format=%h
cp $S/tools3/pk3/orphan_check.py tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py && echo "overlay: patched orphan_check.py"
O=$S/tools3/pre3d/oc; rm -rf $O; mkdir -p $O
nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py $O $O $S/tools3/pre3d/hs.tsv $S/tools3/pre3d/hb.tsv
echo EXIT $?
git reset -q --hard; git clean -fdq rebuild tools ghidra_out
