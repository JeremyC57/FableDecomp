#!/bin/bash
# repatch.sh KIT REPOPATH=NEWFILE...: put new texts of files into k/KIT.patch (private index on origin/FullDecomp-C; the trees are not touched)
k=$1; shift; cd $L/headtree; B=$(git rev-parse origin/FullDecomp-C); export GIT_INDEX_FILE=$L/pm/re_$k.idx; git read-tree $B; { [ -s $L/k/$k.patch ] || true; } && { [ ! -s $L/k/$k.patch ] || git apply --cached $L/k/$k.patch; } || exit 1; cp $L/k/$k.patch $L/pm/$k.patch.old
for x in "$@"; do h=$(git hash-object -w "${x#*=}"); git update-index --add --cacheinfo 100644,$h,"${x%%=*}"; done
git diff --cached --binary $B > $L/k/$k.patch; rm -f $GIT_INDEX_FILE; unset GIT_INDEX_FILE; echo "$k $(grep -c '^diff' $L/k/$k.patch) files"
