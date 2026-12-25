S=/tmp/claude-0/s/912842151751/scratchpad; MYL=$S/lanes/CB2; A=$MYL/r/C_ACTION_1; . $MYL/e.sh; cd $S/wt_cb2_g
TABCMP_EXTRA=$A/new_names.tsv nice python3 $MYL/tools/tabcmp.py $A/e/*.obj > $A/tab.txt 2>&1; awk '{print $4,$5,$6}' $A/tab.txt | sort | uniq -c; grep "BAD\|SHORT\|MANY" $A/tab.txt | cut -c1-400
