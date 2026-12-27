S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h
bash $L/r/vt6.sh C_AISTATE_5 $(cut -f2 $L/r/C_AISTATE_5/classes.tsv | sort -u); . $L/e_g.sh; cd $S/wt_cb2_h; python3 $L/r/AIS/badslots.py C_AISTATE_5; echo VQ_DONE
