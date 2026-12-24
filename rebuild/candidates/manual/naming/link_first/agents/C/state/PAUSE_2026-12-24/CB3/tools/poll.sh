# poll.sh SECONDS: waits up to SECONDS for a change in the queues' logs (gate result, chain end, preb end, fin end), then prints the last lines
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; f(){ grep -hs "GATES_PASS\|STOP\|CHAINDONE\|PREBDONE\|FINDONE\|ALLDONE" $L/gates.log $L/*.chain.log $L/*.pb.log $L/*.fin.log $L/cq.log | md5sum; }
a=$(f); e=$((SECONDS+$1)); while [ $SECONDS -lt $e ] && [ "$(f)" = "$a" ]; do sleep 5; done
echo "$(date +%H:%M) $(uptime | sed 's/.*load/load/')"; tail -n 2 $L/gates.log | cut -c1-160; tail -qn 1 $(ls -t $L/*.chain.log $L/*.pb.log $L/*.fin.log $L/*.build.log | head -4) | cut -c1-200
