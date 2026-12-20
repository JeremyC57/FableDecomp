#!/bin/bash
# mkproot.sh : (re)build $S/p9_cx1/proot = symlinks into $W, with rebuild/include copied (editable for probes)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; R=$S/p9_cx1/proot; rm -rf $R; mkdir -p $R/rebuild
for f in $W/* $W/.[a-z]*; do b=$(basename $f); [ "$b" = rebuild ] || [ "$b" = .git ] || ln -s $f $R/$b; done
for f in $W/rebuild/*; do b=$(basename $f); [ "$b" = include ] || ln -s $f $R/rebuild/$b; done
cp -r $W/rebuild/include $R/rebuild/include; echo proot at $(cd $W; git rev-parse --short=10 HEAD)
