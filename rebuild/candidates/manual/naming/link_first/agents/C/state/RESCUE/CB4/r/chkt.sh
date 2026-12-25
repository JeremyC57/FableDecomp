# chkt.sh KIT: a kit whose tests did not all pass is not built (its build line becomes #STOPT)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; grep -q '^KIT_TESTS .* 0 not PASS' $L/r/$1.tests.out || { sed -i "s/^[a-z0-9]* $1\$/#STOPT &/" $L/r/queue.txt; echo "$1 STOPT" >> $L/r/stop6.txt; }
