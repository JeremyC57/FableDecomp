S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4
until grep -q SDQDONE $L/r/sdq3.out; do sleep 20; done
bash $L/r/sdq.sh C_OTHTAB_2
