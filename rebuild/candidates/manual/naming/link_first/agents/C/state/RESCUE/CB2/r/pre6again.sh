# pre6again.sh KIT : the whole pre-check once more on the built and installed kit (after its go.sh is done), under the locks of bk.sh; the result goes to bk_KIT.out like a build
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1
while pgrep -f "tools/go.sh $K " > /dev/null; do sleep 3; done
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
echo "== pre-check again $K $(date +%T)" >> $L/bk_$K.out
CB2_ENV=$L/e.sh bash $L/tools/pre6.sh $K $L/w_$K >> $L/bk_$K.out 2>&1
