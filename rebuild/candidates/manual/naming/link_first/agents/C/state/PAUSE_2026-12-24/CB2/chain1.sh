L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; export CB2_ENV=$L/e.sh
until grep -qE "^(PRE6 (OK|STOP)|BK STOP)" $L/bk_C_PSC_1.out; do sleep 5; done; mv $L/bk_C_PSC_1.out $L/bk_C_PSC_1.out.1
bash $L/tools/bk.sh C_PSC_1 $L/psc1_all.txt $L/psc_ren.txt $L/psc1_pairs.tsv $L/psc1.patch > $L/bk_C_PSC_1.out 2>&1
bash $L/tools/bk.sh C_SETNONCACHED_1 $L/snc_all.txt $L/snc_ren.txt $L/snc_pairs.tsv $L/snc.patch > $L/bk_C_SETNONCACHED_1.out 2>&1
