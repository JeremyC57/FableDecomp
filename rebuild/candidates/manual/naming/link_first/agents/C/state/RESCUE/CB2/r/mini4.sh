S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
until grep -q AFTER_DONE $L/r/after_vt.log; do sleep 10; done
for K in C_ACTION_2 C_ACTION_8 C_ACTION_9 C_ACTION_10; do bash $L/tools/hk.sh $K > $L/r/$K/hk.log 2>&1; grep "STOP\|REVIEW" $L/r/$K/hk.log | cut -c1-200; bash $L/r/mini.sh $K > $L/r/$K/mini.log 2>&1; echo "== $K"; tail -5 $L/r/$K/mini.log | cut -c1-200; done; echo MINI4_DONE
