# residpre.sh KIT...: fills the private census cache $L/cs/census/cache for the rows residpre.py finds
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh; export S L N LT FABLE_EXE; cd $S/wt_cb4_t; P=$L/cs/census; mkdir -p $P/cache; cp -rsn $S/census/cache/. $P/cache/ 2>/dev/null
for K in "$@"; do python3 $L/r/residpre.py $K $P/cache > $L/r/$K.rpre 2> $L/r/$K.rpre.err; tail -1 $L/r/$K.rpre.err; [ -s $L/r/$K.rpre ] && bash $L/tools/pcache.sh $L/r/$K.rpre; done
