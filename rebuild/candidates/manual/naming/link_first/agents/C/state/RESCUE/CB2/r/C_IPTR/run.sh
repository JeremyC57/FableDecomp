S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; cd $S/wt_cb2_h
for i in $(seq 1 8 400); do R=$(sed -n "$i,$((i+7))p" $L/r/C_IPTR/all.txt); [ -z "$R" ] && break; until awk '{exit !($1<=20)}' /proc/loadavg; do sleep 20; done; flock $S/lanes/trial.lock nice -n 19 python3 $L/r/C_IPTR/iptr.py $R; done; echo "TOOL done iptr"
