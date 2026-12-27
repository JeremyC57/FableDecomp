# handpre.sh KIT : handobj.py on the installed kit, then the whole pre-check once more, under the locks of bk.sh, at the kit's base
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
. $L/e.sh; cd $W; git checkout -q -- .; git clean -fdq rebuild tools ghidra_out; b=$(sed -n "s/^== $K at \([0-9a-f]*\) .*/\1/p" $L/bk_$K.out | tail -1); git checkout -q --detach $b; echo "handpre at $(git log -1 --format=%h)"
python3 $L/tools/handobj.py $KITS/$K $L/w_$K/$K || exit 1
CB2_ENV=$L/e.sh nice -n 8 bash $L/tools/pre6.sh $K $L/w_$K >> $L/bk_$K.out 2>&1; tail -1 $L/bk_$K.out
