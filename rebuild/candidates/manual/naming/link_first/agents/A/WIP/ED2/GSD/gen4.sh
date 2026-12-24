# gen4.sh : GetDef kit: view4's headers = HEAD's (+ kit 2's when it has not landed), all drafts made again from HEAD's rows, patch in $L/gsd/k4.patch
cd $W; V=$L/view4; O=$L/gsd/k4; rm -rf "${L:?}/gsd/k4"; mkdir -p $O/a $O/b
export K2=; git log -200 --format=%s HEAD | grep -q "LF kit E2_GETSUBDEF_2" || K2=open      # TRIAL=1: patch against HEAD without the two rows of kit 2 (its header text comes with the patch)
git archive HEAD rebuild/include | tar -x -C $O/a
[ "$K2" = open ] && (cd $O/a && git apply --unsafe-paths --include='rebuild/include/*' --directory="" $L/gsd/k2.patch 2>/dev/null || patch -s -p1 -f < <(awk '/^diff /{p=/rebuild\/include/} p' $L/gsd/k2.patch))
rm -rf "${V:?}/rebuild/include"; cp -a $O/a/rebuild/include $V/rebuild/include; rm -f $V/draft/*.cpp
for i in 1 2 3 4 5 6 7 8 9 10 11; do python3 $KEEP/GSD/gd$i.py || { echo "gd$i FAILED"; exit 1; }; done
rm -f $V/draft/00513b60.cpp $V/draft/005794c3.cpp $V/draft/00579786.cpp      # E2_LISTNAMES_1
[ -n "$TRIAL" ] && rm -f $V/draft/005b4eba.cpp $V/draft/00646dbd.cpp $V/draft/00706b50.cpp
for p in $V/draft/*.cpp; do a=$(basename $p .cpp); f=$(git ls-files "rebuild/src/compiled/*/*/*_$a.cpp"); mkdir -p $O/a/$(dirname $f) $O/b/$(dirname $f)
 if [ -n "$K2" ] && [ $a = 005b4eba -o $a = 00646dbd ]; then cp $L/view/draft/$a.cpp $O/a/$f; else git show HEAD:$f > $O/a/$f; fi; cp $p $O/b/$f; done
for h in $(cd $V && find rebuild/include -type f); do cmp -s $O/a/$h $V/$h && rm $O/a/$h || { mkdir -p $O/b/$(dirname $h); cp $V/$h $O/b/$h; echo "header $h"; }; done
[ -n "$TRIAL" ] && for h in $(cd $O/b && find rebuild/include -type f); do git show HEAD:$h > $O/a/$h; done
cd $O; find a -type d -empty -delete; diff -ruN a b > $L/gsd/k4.patch; echo "K2 '$K2' files $(grep -c '^+++' $L/gsd/k4.patch) bytes $(wc -c < $L/gsd/k4.patch)"
