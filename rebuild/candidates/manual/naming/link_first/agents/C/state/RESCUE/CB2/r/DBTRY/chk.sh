S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_PGUIDEF_1; R=$L/r/$K
bash $L/tools/rehd.sh $K > $R/rehd.out 2>&1; bash $L/r/copychk.sh $K > $R/copychk.txt 2>&1; (. $L/e_g.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $S/wt_cb2_g; python3 $L/tools/calltgt.py $K > $R/calltgt.txt 2>&1)
(. $L/e.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; KT_RAW=1 TT=wt_cb2_h bash $L/tools/ktest.sh $K); bash $L/tools/hdreqd.sh $K > $R/hdreqd.txt 2>&1; bash $L/tools/specgap.sh $K > $R/specgap.txt; echo CHK_DONE >> $R/specgap.txt
