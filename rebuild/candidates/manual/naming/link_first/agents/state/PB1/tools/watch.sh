#!/bin/bash
# watch.sh : exit when a chain log (b_/c_) changes its last line to a terminal state not seen at start
D=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_pb1
snap(){ for f in $D/b_*.log $D/c_*.log; do echo "$f $(tail -1 $f 2>/dev/null)"; done | grep -E "CHAIN_DONE|_STOP|BAD" ; }
s0=$(snap); for i in $(seq 1 700); do sleep 10; s1=$(snap); [ "$s1" != "$s0" ] && { diff <(echo "$s0") <(echo "$s1") | grep "^>" ; exit 0; }; done; echo TIMEOUT
