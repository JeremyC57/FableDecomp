# glock.sh COMMAND.. : a command by hand that reads wt_cb2_g for more than a moment (orphan_check, census); no gate or build changes the tree meanwhile
exec flock -w 7200 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/G.lock "$@"
