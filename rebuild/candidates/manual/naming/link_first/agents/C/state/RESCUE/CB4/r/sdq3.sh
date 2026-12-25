L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4
until grep -q SDQDONE $L/r/sdq2.out; do sleep 20; done
bash $L/r/sdq.sh C_OTHTAB_1
