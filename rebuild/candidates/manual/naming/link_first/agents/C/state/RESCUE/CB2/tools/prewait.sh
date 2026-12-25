# prewait.sh KIT : pre6 alone on an assembled kit, in the queue's worktree, after the job that holds the locks (HEAD of the tree = the newest FullDecomp-C)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1
exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C
echo "== $K pre6 alone at $(git log -1 --format=%h) $(date +%T)"
for f in $(cut -f1 $KITS/$K/FILES.tsv | grep '^rebuild/'); do [ "$(git rev-parse --verify -q HEAD:$f 2>/dev/null)" = "$(git rev-parse --verify -q $2:$f 2>/dev/null)" ] || { echo "PRE6 STOP $K: $f changed since $2"; exit 1; }; done
CB2_ENV=$L/e.sh bash $L/tools/pre6.sh $K $L/w_$K
