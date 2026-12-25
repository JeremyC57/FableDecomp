# tl.sh COMMAND...: one step of a longer trial under the shared lock of all four builders (main, 02:04: one trial at nice 19 on the whole machine); the lock is held for this step only. Waits in the lock's queue (a polling -n never got its turn).
exec flock /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock nice -n 19 "$@"
