#!/bin/bash
# mkproot.sh [REV] : $S/p9_lf16/proot = symlinks into wt_coord (read only) + rebuild/include from REV (default origin FullDecomp FETCH_HEAD of wt_lf3) extracted (editable for probes)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; R=$S/p9_lf16/proot; G=$S/wt_lf3; L=$S/wt_coord
git -C $G fetch -q origin FullDecomp; rev=${1:-$(git -C $G rev-parse FETCH_HEAD)}; rm -rf $R; mkdir -p $R/rebuild
for f in $L/* $L/.[a-z]*; do b=$(basename $f); [ "$b" = rebuild ] || [ "$b" = .git ] || ln -s $f $R/$b; done
for f in $L/rebuild/*; do b=$(basename $f); [ "$b" = include ] || ln -s $f $R/rebuild/$b; done
git -C $G archive $rev rebuild/include | tar -x -C $R; echo proot include at $(git -C $G rev-parse --short=10 $rev)
