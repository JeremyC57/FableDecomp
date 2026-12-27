# hk.sh KIT : header kit: in.txt from e/*.cpp (minus out.txt), patches, more.patch from inc/engine/*.h against HEAD, lmod
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; . $L/e.sh; cd $S/${TRE:-wt_cb2_g}
ls $R/e/*.cpp | xargs -n1 basename | sed 's/.cpp//' | grep -vxFf <(awk '{print $1}' $R/out.txt 2>/dev/null; echo none) > $R/in.txt; cp $R/in.txt $R/all.txt
for a in $(cat $R/in.txt); do python3 $L/tools/mkp.py $K $a >/dev/null; done; rm -rf "${R:?}/hd"
python3 $L/tools/pinassert.py $K   # 2026-12-26: moved plain asserts keep the line number of HEAD (C_MAPTAB_1)
for h in $(cd $R/inc; ls */*.h); do d=rebuild/include/$(dirname $h); mkdir -p $R/hd/a/$d $R/hd/b/$d; git cat-file -e HEAD:rebuild/include/$h 2>/dev/null && git show HEAD:rebuild/include/$h > $R/hd/a/rebuild/include/$h; cp $R/inc/$h $R/hd/b/rebuild/include/$h; done
(cd $R/hd; git diff --no-index a b | sed 's#a/a/#a/#g;s#b/b/#b/#g' > $R/more.patch); git apply --check $R/more.patch && echo "headers $(grep -c '^diff' $R/more.patch) rows $(wc -l < $R/in.txt)"; [ -f $R/rdir ] || echo $S/r2/R3 > $R/rdir; TRE=$TRE bash $L/tools/lmod.sh $K
