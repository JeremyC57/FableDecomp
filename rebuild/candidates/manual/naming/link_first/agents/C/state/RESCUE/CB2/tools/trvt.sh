# trvt.sh KIT : trial of all rows (trn19.sh, r/KIT/tall), then the class-table preview (vt6.sh) and the selection list; hold trial.lock around it
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K
bash $L/r/trn19.sh $K tall $(cat $R/in.txt); mkdir -p $R/cmp
grep -E "^00[0-9a-f]{6} " $R/tall | grep -v " EQUAL" | cut -c1-140
bash $L/r/vt6.sh $K; grep -v " OK |" $R/vt6.txt; python3 $L/tools/selchange.py $K | cut -c1-300; echo "TRVT DONE $K $(date +%T)"
