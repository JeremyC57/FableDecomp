S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; cd $S/wt_cb2_h; K=$1; shift; : > $L/r/$K/try.out
for a in ${@:-$(ls $L/r/$K/e/*.cpp | xargs -n1 basename | sed 's/.cpp//')}; do TT=wt_cb2_h XF="-IZ:$L/r/$K/inc" nice -n 19 bash $L/tools/try1.sh $K $a >> $L/r/$K/try.out 2>&1; done; echo TRY_DONE >> $L/r/$K/try.out
