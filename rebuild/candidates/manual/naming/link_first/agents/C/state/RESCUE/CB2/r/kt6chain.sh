while ! grep -q T_DONE /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_KRAKEN_1/try.out 2>/dev/null; do sleep 15; done
TT=wt_cb2_h flock /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock nice -n 19 bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/ktest.sh C_ACTION_6 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_6/ktest.log 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/nd.sh C_ACTION_3 C_ACTION_5 C_ACTION_7 C_ACTION_6 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/ndchain.log 2>&1
