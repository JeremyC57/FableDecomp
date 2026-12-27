# all.sh : every check of C_PGUIDEF_1 on the present texts, in the right order (sd7 after copychk)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_PGUIDEF_1; Q=$L/r/$K
[ -n "$NOTRIAL" ] || bash $L/r/trn.sh $K tfin $(cat $Q/in.txt) > $L/r/DBTRY/tfin.out 2>&1; bash $L/r/DBTRY/chk.sh; python3 $L/tools/pkdok.py $K > $Q/pkdok.txt 2>&1
bash $L/r/acc.sh $K > $Q/acc.txt 2>&1; bash $L/r/sd7.sh $K > $Q/sd7.txt 2>&1; echo ALL_DONE >> $Q/sd7.txt
