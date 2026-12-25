S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4
bash $L/r/qkw.sh C_DEFTAB_2F $(cat $L/in/C_DEFTAB_2F/rows.txt); bash $L/r/qkw.sh C_DEFTAB_4F $(cat $L/in/C_DEFTAB_4F/rows.txt)
source $L/e.sh; cd $S/wt_coord; export FABLE_ROOT=$S/wt_coord; for k in C_DEFTAB_3F C_DEFTAB_3G C_DEFTAB_10 C_DEFTAB_5 C_PRIMTAB_2 C_SHADERTAB_1 C_DEFTAB_2F C_DEFTAB_4F O_P4 O_PT3 O_PT4 O_OTH; do flock $S/lanes/trial.lock nice -n 19 python3 $L/r/clash.py $k; done; echo CL2DONE
