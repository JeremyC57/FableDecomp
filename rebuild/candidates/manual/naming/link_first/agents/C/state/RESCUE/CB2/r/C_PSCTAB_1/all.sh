# all.sh : the checks of C_PSCTAB_1 before its build
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_PSCTAB_1; Q=$L/r/$K
bash $L/tools/rehd.sh $K > $Q/rehd.out 2>&1; bash $L/r/trn.sh $K tfin $(cat $Q/in.txt) > /dev/null 2>&1
(. $L/e.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; KT_RAW=1 TT=wt_cb2_h bash $L/tools/ktest.sh $K); bash $L/r/copychk.sh $K > $Q/copychk.txt 2>&1
bash $L/tools/hdreqd.sh $K > $Q/hdreqd.txt 2>&1; echo ALL_DONE >> $Q/hdreqd.txt
