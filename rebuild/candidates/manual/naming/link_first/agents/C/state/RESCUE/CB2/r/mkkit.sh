# mkkit.sh KIT : after a trial (try2.out EQUAL): in.txt, tabs.tsv from the tool's table list, HAND0/new_names, README generator from C_ACTION_3
K=$1; . /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; R=$L/r/$K; cd $S/wt_cb2_g; cp $R/e_rows.txt $R/in.txt; cp $R/try2.out $R/try.out; export L; python3 $L/tools/names0.py $K
