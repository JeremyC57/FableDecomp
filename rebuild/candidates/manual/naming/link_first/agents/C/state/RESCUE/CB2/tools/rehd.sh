# rehd.sh KIT : patches of every edited row (e/*.cpp) and more.patch (inc/**) against the present head, in.txt untouched (it may hold rows without an edit)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; H=$S/wt_cb2_h
git -C $H checkout -q --detach origin/FullDecomp-C
for f in $R/e/*.cpp; do a=$(basename $f .cpp); python3 $L/tools/mkp.py $K $a >/dev/null || echo "mkp failed $a"; grep -qx $a $R/in.txt || echo "e/$a.cpp is no row of the kit"; done
for a in $(ls $R/patches | grep -xE '[0-9a-f]{8}\.patch' | cut -c1-8); do [ -f $R/e/$a.cpp ] || echo "patch without text $a"; done
(cd $H; python3 $L/tools/pinassert.py $K)
rm -rf $R/hd; mkdir -p $R/hd/a $R/hd/b
(cd $R/inc && find . -type f -name '*.h') | sed 's#^\./##' | while read f; do p=rebuild/include/$f; mkdir -p $R/hd/a/$(dirname $p) $R/hd/b/$(dirname $p); git -C $H show HEAD:$p > $R/hd/a/$p 2>/dev/null || { rm -f $R/hd/a/$p; echo "new header $f"; }; cp $R/inc/$f $R/hd/b/$p; done
(cd $R/hd; git diff --no-index a b | sed 's#a/a/#a/#g;s#b/b/#b/#g' > $R/more.patch); git -C $H apply --check $R/more.patch && echo "REHD $K rows $(ls $R/e/*.cpp | wc -l) headers $(grep -c '^diff' $R/more.patch) apply"
# 2026-12-27: a draft header that was taken from an older head would take away what landed since (CPlayerGui.h after C_PGUIDEF_1): name every line of HEAD that the patch removes
grep -E '^-[^-]' $R/more.patch | cut -c1-140 | sed "s/^/REHD $K takes away: /" | head -12
