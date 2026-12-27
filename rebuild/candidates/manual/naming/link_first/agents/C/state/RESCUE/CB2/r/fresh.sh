# fresh.sh KIT [TT]: compile again every e/ROW.cpp that is newer than its object, one at a time, then vt6.sh
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; cd $S/${2:-wt_cb2_g}; export TT=${2:-wt_cb2_g}; . $L/e.sh; : > $R/fresh.out
for a in $(cat $R/in.txt); do [ $R/e/$a.obj -nt $R/e/$a.cpp ] && continue; grep -q "../src/compiled/" $R/e/$a.cpp && [ -f $R/e/$a.obj ] && [ $R/e/$a.obj -nt $R/in.txt ] && continue
 XF="-IZ:$R/inc" nice -n 10 bash $L/tools/try1.sh $K $a >> $R/fresh.out 2>&1; done
bash $L/r/vt6.sh $K; echo FRESH_DONE >> $R/fresh.out
