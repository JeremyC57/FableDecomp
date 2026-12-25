# tries.sh KIT ROW... : try1 one row after the other, output r/KIT/tries.out (run in the background)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; shift; for a in "$@"; do timeout 150 bash $L/tools/try1.sh $K $a 2>&1 | cut -c1-230 | head -25; done > $L/r/$K/tries.out; echo TRIES_DONE >> $L/r/$K/tries.out
