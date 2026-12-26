# runvars.sh ROW var.. : one trial per variant folder r/C_VAR_var, under trial.lock
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; A=$1; shift
for v in "$@"; do flock -w 9000 $S/lanes/trial.lock nice -n 19 bash $L/r/trn19.sh C_VAR_$v o_$A $A; echo "$v $(grep -m1 "^$A" $L/r/C_VAR_$v/o_$A | cut -c1-150)"; done > $L/r/vars_$A.out 2>&1; echo VARS_DONE >> $L/r/vars_$A.out
