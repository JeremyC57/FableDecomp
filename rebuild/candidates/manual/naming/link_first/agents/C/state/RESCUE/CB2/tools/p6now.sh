# p6now.sh KIT : pre6 of an installed, built kit on the current origin/FullDecomp-C (wt_cb2 moved there), with my two locks. Output appended to bk_KIT.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; echo "== pre6 of $K at $(git log -1 --format=%h) $(date +%T)" >> $L/bk_$K.out
CB2_ENV=$L/e.sh bash $L/tools/pre6.sh $K $L/w_$K >> $L/bk_$K.out 2>&1
