S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
flock $S/lanes/trial.lock bash $L/r/trn19.sh C_ACTION_3 hd3.out 00953630 00953d60
grep " EQUAL\| DIFF\|ERR" $L/r/C_ACTION_3/hd3.out | cut -c1-150
bash $L/r/sk2.sh C_ACTION_11
grep -v " EQUAL" $L/r/C_ACTION_11/try.out | grep "^00" | cut -c1-150
for K in C_ACTION_3 C_ACTION_11 C_ACTION_7; do echo "=== $K"; bash $L/r/mini.sh $K; done; echo HD11_DONE
