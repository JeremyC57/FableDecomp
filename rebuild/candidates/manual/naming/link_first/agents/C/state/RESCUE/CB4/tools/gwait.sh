# gwait.sh KIT: waits for the kit's result line in gates.log
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; until grep -q "$1.*\(GATES_PASS\|STOP\|NOT GATED\)" $L/gates.log; do sleep 15; done; tail -n 4 $L/gates.log | cut -c1-300; tail -5 $L/$1.land_check.log | cut -c1-300
