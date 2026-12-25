# waitg.sh: the queue waits until the gate of C_SIG_1 is through (main: the gate goes ahead of builds and trials)
until grep -q ALLDONE /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/gate_X.out; do sleep 10; done
