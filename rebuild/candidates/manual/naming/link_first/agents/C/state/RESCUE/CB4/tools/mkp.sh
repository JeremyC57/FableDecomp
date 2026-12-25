# mkp.sh KIT: patches (one per row) and the name table of the kit's present sources (in/KIT/src) in $L/r/KIT.w/ for rk1.sh; run while wt_cb4 is free
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; source $L/cb.sh; cd $W; K=$1; R=$L/r/$K.w; mkdir -p $R/patches; rm -f $R/patches/*; git checkout -q -- .
for f in $L/in/$K/src/*.cpp; do r=$(basename $f .cpp); t=$(ls rebuild/src/compiled/*/*/*_$r.cpp); cp $f $t; git diff -- $t > $R/patches/$r.patch; done; git checkout -q -- .
{ printf 'row\tnew_names\n'; cat $L/r/C_*/ren.txt $L/r/X2/ren.txt $L/in/$K/names.txt 2>/dev/null | sed 's/=/\t/' ; } > $R/ALL.tsv; wc -l < $R/ALL.tsv
