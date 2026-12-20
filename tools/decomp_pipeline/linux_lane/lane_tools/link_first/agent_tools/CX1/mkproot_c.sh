#!/bin/bash
# mkproot_c.sh [ROOT] (CX1d): ROOT (default $S/p9_cx1/proot_c) = symlinks into $S/wt_cx1 except rebuild/include and rebuild/oracles,
# which are git-archive copies of the fetched tip (so tries never read the worktree while a build changes it).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_cx1; R=${1:-$S/p9_cx1/proot_c}
rm -rf $R; mkdir -p $R/rebuild; TIP=$(git -C $W rev-parse origin/FullDecomp)
for f in $W/* $W/.[a-z]*; do b=$(basename $f); [ "$b" = rebuild ] || [ "$b" = .git ] || ln -s $f $R/$b; done
for f in $W/rebuild/*; do b=$(basename $f); [ "$b" = include ] || [ "$b" = oracles ] || ln -s $f $R/rebuild/$b; done
git -C $W archive $TIP rebuild/include rebuild/oracles | tar -x -C $R; echo "proot_c at ${TIP:0:10}" | tee $R/TIP
