S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L FABLE_EXE; unset X2; K=C_IPTR_3
bash $L/tools/hk.sh $K 2>&1 | tail -2; bash $L/r/trn19.sh $K try8.out $(cat $L/r/$K/in.txt); mv $L/r/$K/try8.out $L/r/$K/try.out; grep "^0" $L/r/$K/try.out | grep -vc EQUAL; bash $L/r/mini.sh $K > $L/r/$K/mini.log 2>&1; cat $L/r/$K/mini.log; echo RE3_DONE
