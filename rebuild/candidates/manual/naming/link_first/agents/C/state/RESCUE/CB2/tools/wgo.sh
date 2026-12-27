# wgo.sh KIT SINCE : waits until go.sh of KIT, started after the epoch SINCE, has stopped or handed over to bk.sh; prints the end of its output
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; G=$L/r/$1/go.out; B=$L/bk_$1.out
while :; do [ "$(stat -c %Y $G 2>/dev/null || echo 0)" -ge $2 ] && { grep -q "GO STOP" $G && break; [ "$(stat -c %Y $B 2>/dev/null || echo 0)" -ge $2 ] && break; }; sleep 5; done
grep -vE "^(    |SELECTION|ALIGN )" $G | tail -14 | cut -c1-300; tail -3 $B 2>/dev/null
