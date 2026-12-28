L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; tail -1 $L/r/C_MOVIE_1/chain.out | grep -q CHAIN_DONE && (flock 9; echo "GO C_MOVIE_1 $L/r/C_MOVIE_1/rdir" >> $L/queue.txt) 9> $L/queue.lock
