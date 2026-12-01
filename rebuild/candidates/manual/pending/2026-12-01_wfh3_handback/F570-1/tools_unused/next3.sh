#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# next3.sh: if no item-3 batch job is alive (kill -0 on the saved PID), report the finished batch and launch the lowest batch that has no
# b_NNN.done and no run_NNN.out yet (one heavy compile at a time). Prints one status line.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1; D=$A/work/i3
if [ -f $D/b.pid ] && kill -0 $(cat $D/b.pid) 2>/dev/null; then echo "RUNNING $(cat $D/b.cur 2>/dev/null) $(date +%T)"; exit 0; fi
[ -f $D/b.cur ] && { c=$(cat $D/b.cur); echo "DONE $c $(cat $D/slots_$c.out 2>/dev/null) fail=$(grep -c FAIL $D/cen_$c.out 2>/dev/null)"; }
[ "${1:-}" = "nolaunch" ] && exit 0
for f in $(ls $D/batch_* | sort); do n=${f##*_}; [ -f $D/b_$n.done ] || [ -f $D/run_$n.out ] || { nohup $A/tools/vtc3.sh $n > $D/run_$n.out 2>&1 & echo $! > $D/b.pid; echo $n > $D/b.cur; echo "LAUNCHED $n $(date +%T)"; exit 0; }; done
echo "ALL_LAUNCHED"
