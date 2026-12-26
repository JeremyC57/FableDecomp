# mkpatch.sh KEEPFOLDER HEADER.. : (small tree $L/w2, BASE set) edits.patch of the kit's rows and headers against BASE, as they stand in the small tree; for `git apply` in a clean worktree
cd $L/w2; k=$1; shift; o=$KEEP/$k/edits.patch; : > $o
for f in $(for h in "$@"; do echo rebuild/include/engine/$h; done; for a in $(cat $KEEP/$k/rows.txt); do ls rebuild/src/compiled/*/*/*_$a.cpp; done); do git -C $W show $BASE:$f > $L/x.base; cmp -s $L/x.base $f || { echo "diff --git a/$f b/$f"; diff -u --label a/$f --label b/$f $L/x.base $f; } >> $o; done
echo "$k $(grep -c '^diff' $o) files, base $BASE"
