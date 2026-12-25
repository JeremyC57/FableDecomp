# mksrc.sh KIT : r/KIT/src/compiled/.. = the kit's texts under their paths, for trials of thin rows that include them
S=/tmp/claude-0/s/912842151751/scratchpad; R=$S/lanes/CB2/r/$1; cd $S/wt_cb2_g
for f in $R/e/*.cpp; do a=$(basename $f .cpp); p=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); mkdir -p $R/$(dirname ${p#rebuild/}); cmp -s $f $R/${p#rebuild/} || cp -p $f $R/${p#rebuild/}; done
