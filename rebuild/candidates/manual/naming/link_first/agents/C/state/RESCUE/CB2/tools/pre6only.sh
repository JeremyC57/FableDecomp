# pre6only.sh KIT : the whole pre-check once more on the objects of the last build (after a line file such as VT_GONE.tsv was added), under the locks of bk.sh, in the tree wt_cb2 at the kit's base
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
if [ -n "$2" ]; then cd $S/wt_cb2 && git checkout -q -- . && git clean -fdq rebuild tools ghidra_out && git checkout -q --detach $2 || { echo "PRE6ONLY STOP: tree not at $2"; exit 1; }; fi   # $2: the kit's base (another kit may have been built since)
echo "PRE6ONLY tree $(git -C $S/wt_cb2 rev-parse --short=10 HEAD)"
CB2_ENV=$L/e.sh nice -n 8 bash $L/tools/pre6.sh $K $L/w_$K >> $L/bk_$K.out 2>&1; tail -1 $L/bk_$K.out
