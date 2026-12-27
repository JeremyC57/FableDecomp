L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; for k in "$@"; do while [ "$(cut -d. -f1 /proc/loadavg)" -gt 18 ]; do sleep 10; done; bash $L/r/pt.sh $k; done; echo PTALLDONE >> $L/r/ptall.out
