S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; N=$L/r/C_MODETAB_2; . $L/e.sh; cd $S/wt_cb2_g
TABCMP_EXTRA=$N/tab_names.tsv nice python3 $L/tools/tabcmp.py $N/e/*.obj > $N/tab.txt 2>&1; nice python3 $L/tools/tabcmp.py $N/cmp/*.head.obj > $N/tab_head.txt 2>&1
