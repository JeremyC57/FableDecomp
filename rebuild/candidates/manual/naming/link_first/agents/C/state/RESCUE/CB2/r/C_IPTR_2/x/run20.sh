S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L FABLE_EXE; R=$L/r/C_IPTR_2; [ -d $R/inc ] && export X2="-IZ:$R/inc"
bash $L/r/trn19.sh C_IPTR_2 n20.out $(cat $R/x/new20.lst); bash $L/r/mini.sh C_IPTR_2 > $R/mini.log 2>&1; echo RUN20_DONE
