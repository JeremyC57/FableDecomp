S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_PSCTAB_1; Q=$L/r/$K
(. $L/e_g.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $S/wt_cb2_g; python3 $L/tools/calltgt.py $K > $Q/calltgt.txt 2>&1); bash $L/tools/specgap.sh $K > $Q/specgap.txt 2>&1
bash $L/r/acc.sh $K > $Q/acc.txt 2>&1; bash $L/r/sd7.sh $K > $Q/sd7.txt 2>&1; bash $L/tools/hdreqd.sh $K; echo CHK2_DONE >> $Q/hdreqd.txt
