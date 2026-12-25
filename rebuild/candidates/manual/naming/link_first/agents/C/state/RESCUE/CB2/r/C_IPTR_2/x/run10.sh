S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L FABLE_EXE; R=$L/r/C_IPTR_2; export X2="-IZ:$R/inc"
bash $L/r/trn19.sh C_IPTR_2 n10.out $(cut -d' ' -f1 $R/x/sz); grep -c " EQUAL" $R/n10.out; bash $L/r/copychk.sh C_IPTR_2 | tail -4 | cut -c1-200; echo RUN10_DONE
