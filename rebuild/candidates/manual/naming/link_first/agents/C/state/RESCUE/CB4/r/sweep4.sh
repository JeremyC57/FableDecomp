until tail -1 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/d3s.out 2>/dev/null | grep -q ^DONE; do sleep 10; done
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/e.sh; cd /tmp/claude-0/s/912842151751/scratchpad/wt_coord
D=$(awk '{print $1}' /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tt/as_a.log | sort -u); R=$(for r in $(cat /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tt/sw2.txt); do echo "$D" | grep -qx $r || echo $r; done)
nice -n 19 python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/autoshare.py /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tt/as $R > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tt/as.log 2>&1; echo SWEEP2DONE >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tt/as.log
