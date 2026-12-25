source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
env -i HOME=$HOME PATH=$PATH flock /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock nice -n 19 bash $S/lanes/CB3/r2s/tabtool.sh $L/v12/tt3 $L/v12/T3.tsv
