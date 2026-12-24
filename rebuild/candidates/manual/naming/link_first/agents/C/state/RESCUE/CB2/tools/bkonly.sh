# bkonly.sh KIT : the build of go.sh again with the b_* files of the last go.sh run
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; T=$L/tools
bash $T/textcens.sh $K fill
CB2_ENV=$L/e.sh bash $T/bk.sh $K $R/b_all.txt $R/b_ren.txt $R/b_pairs.tsv $R/b.patch > $L/bk_$K.out 2>&1
echo "GO build ended $K $(date +%T)"
