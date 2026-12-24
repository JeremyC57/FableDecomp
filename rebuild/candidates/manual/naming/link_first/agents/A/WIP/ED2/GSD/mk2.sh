# mk2.sh [REF] : kit-2 patch: the view's drafts and headers (made on BASE) merged three-way onto REF
cd $W; REF=${1:-origin/FullDecomp}; BASE=2a02032578; O=$L/gsd/k2; rm -rf "${L:?}/gsd/k2"; mkdir -p $O/a $O/b
R="005d9320 005130a0 0059350c 005bade1 005b1e5a 005af64e 005b0aac 005b4eba 005bd82e 005bf654 005d94b0 00646dbd 006bffd0 006d7960 0071ce80 00772250 00773950 00773e10 00774100 007744a0 007f4e80 007f4f40 007f4f80 008a1360 00927f30 0094bb20"
one(){ f=$1; n=$2; mkdir -p $O/a/$(dirname $f) $O/b/$(dirname $f); git show $REF:$f > $O/a/$f; git show $BASE:$f > $O/base.txt; cp $n $O/b/$f
 if ! cmp -s $O/a/$f $O/base.txt; then git merge-file -q $O/b/$f $O/base.txt $O/a/$f && echo "MERGED $f" || echo "CONFLICT $f"; fi; cmp -s $O/a/$f $O/b/$f && { rm $O/a/$f $O/b/$f; echo "same as REF $f"; }; }
for a in $R; do one $(git ls-files "rebuild/src/compiled/*/*/*_$a.cpp") $L/view/draft/$a.cpp; done
for h in $(cd $L/view/rebuild/include && find . -type f | sed 's|^\./||'); do f=rebuild/include/$h; git show $BASE:$f 2>/dev/null | cmp -s - $L/view/$f && continue; echo "header $f"; one $f $L/view/$f; done
cd $O; diff -ruN a b > $L/gsd/k2.patch; grep -c "^+++" $L/gsd/k2.patch; wc -c < $L/gsd/k2.patch
