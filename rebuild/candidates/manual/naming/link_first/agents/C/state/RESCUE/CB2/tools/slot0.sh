# slot0.sh KIT : CB1's slot0.py on the vtgate2 logs of r/KIT/vt6 (now_*.txt) with r/KIT/HAND0.tsv
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export FABLE_EXE; cd $S/wt_cb2_g; R=$L/r/$1; cat $R/vt6/now_*.txt > $R/slot0.log; python3 $S/lanes/CB1/t/slot0.py $R/slot0.log $R/HAND0.tsv
