while ! grep -q "CHAIN2 done" /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/chain2.log; do sleep 15; done
X2="-IZ:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/x2" bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/tr.sh C_ACTION_7 try5.out 0087e690
flock /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/vt6.sh C_ACTION_7 0087e690 008c3ee0 008e4770 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_7/vt6.log 2>&1
echo CHAIN2B done
