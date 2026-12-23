#!/bin/bash
# wq.sh KDIR KIT [inc] : checks and gate on the shared worktree, then the include-row tests when asked
cd /opt/fable_lane/p9_b4; [ -f $1/HOLD ] && { echo "$2 HELD: $(cat $1/HOLD)"; exit 1; }; grep -q BUILD_OK $1/runb.log || { echo "$2 NOT_BUILT"; exit 1; }
bash tools/seqN.sh $1 $2; grep -v 'EQUAL LEAFEQ' $1/post.log | tail -7 | cut -c1-260; tail -3 $1/gate.out 2>/dev/null | cut -c1-300; [ -n "$3" ] && bash tools/inc.sh $2
