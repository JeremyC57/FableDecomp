# hk.sh KIT : header kit: in.txt from e/*.cpp (minus out.txt), patches, more.patch from inc/engine/*.h against HEAD, lmod
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; . $L/e.sh; cd $S/wt_cb2_g
ls $R/e/*.cpp | xargs -n1 basename | sed 's/.cpp//' | grep -vxFf <(awk '{print $1}' $R/out.txt 2>/dev/null; echo none) > $R/in.txt; cp $R/in.txt $R/all.txt
for a in $(cat $R/in.txt); do python3 $L/tools/mkp.py $K $a >/dev/null; done; rm -rf "${R:?}/hd"
for h in $(ls $R/inc/engine); do mkdir -p $R/hd/a/rebuild/include/engine $R/hd/b/rebuild/include/engine; git show HEAD:rebuild/include/engine/$h > $R/hd/a/rebuild/include/engine/$h; cp $R/inc/engine/$h $R/hd/b/rebuild/include/engine/$h; done
(cd $R/hd; git diff --no-index a b | sed 's#a/a/#a/#g;s#b/b/#b/#g' > $R/more.patch); git apply --check $R/more.patch && echo "headers $(grep -c '^diff' $R/more.patch) rows $(wc -l < $R/in.txt)"; [ -f $R/rdir ] || echo $S/r2/R3 > $R/rdir; bash $L/tools/lmod.sh $K
