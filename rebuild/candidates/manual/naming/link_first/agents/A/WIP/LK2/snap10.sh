#!/bin/bash
# snap.sh: waits for the census, pins the FullDecomp tip in lanes/LK2/root, builds the objects and tables of the snapshot
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
[ "$(git -C $L/root rev-parse HEAD)" = bfafb86bb498fd65fd6f33f5687cabd851e6b62e ] || { echo "snap.sh FAILED pin"; exit 1; }
echo "prefix $WINEPREFIX"; date -u
echo "census worktree $(git -C $S/wt_census rev-parse HEAD); files that differ in what is compiled:"
git -C $W diff --stat $(git -C $S/wt_census rev-parse HEAD) $(git -C $L/root rev-parse HEAD) -- rebuild/src rebuild/include rebuild/oracles rebuild/build_candidates.ps1 tools/decomp_pipeline ':!tools/decomp_pipeline/linux_lane' | tail -8
P=$W/tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe; export LP=$L/lp1 FABLE_ROOT=$L/root CENSUS
mkdir -p $LP; ls $CENSUS | wc -l
nice -n 10 python3 $P/build_objs.py ${1:-2} || { echo "snap.sh FAILED build"; exit 1; }
date -u; ls $LP/obj | wc -l; awk '{split($0,a," "); if (a[4] != a[6]) print}' $LP/compile.log | cut -c1-300 | head -20
bash $P/tables.sh || { echo "snap.sh FAILED tables"; exit 1; }
date -u; echo "snap.sh ended rc 0"
