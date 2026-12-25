#!/bin/bash
# mini.sh KIT : trial checks of a prepared kit in one go -> r/KIT/mini.log
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; . $L/e_g.sh; export L FABLE_EXE; [ -d $R/inc ] && export X2="-IZ:$R/inc"
nice -n 10 bash $L/r/vt6.sh $K; grep -v "OK | GATE2 OK" $R/vt6.txt; bash $L/r/copychk.sh $K | grep -v THROUGH | cut -c1-260
python3 $L/r/g1.py $K 2>&1 | tail -4 | cut -c1-250; python3 $L/r/newspell.py $K 2>&1 | tail -4 | cut -c1-250; bash $L/r/acc.sh $K 2>&1 | tail -4 | cut -c1-250; bash $L/r/prekit.sh $K 2>&1 | cut -c1-250 | tail -14; echo MINI_DONE
