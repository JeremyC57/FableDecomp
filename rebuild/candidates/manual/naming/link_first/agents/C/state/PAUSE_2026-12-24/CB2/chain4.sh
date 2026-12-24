L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; export CB2_ENV=$L/r.sh
until grep -qE "^(PRE6 (OK|STOP)|BK STOP)" $L/bk_C_IPRIM_2.out; do sleep 5; done
until [ ! -f $L/hold_r ]; do sleep 5; done
bash $L/tools/bk.sh C_PMAN_1 $L/pman_all.txt $L/pman_ren.txt $L/pman_pairs.tsv $L/pman.patch > $L/bk_C_PMAN_1.out 2>&1
