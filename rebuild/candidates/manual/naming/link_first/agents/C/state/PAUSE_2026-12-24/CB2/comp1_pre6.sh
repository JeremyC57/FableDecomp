until grep -q CP2DONE /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/cp2_build.out; do sleep 3; done
export CB2_ENV=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r.sh; source $CB2_ENV; exec 9> $L/R.lock; flock 9
bash $L/tools/pre6.sh C_COMP_1 $L/w_C_COMP_1
