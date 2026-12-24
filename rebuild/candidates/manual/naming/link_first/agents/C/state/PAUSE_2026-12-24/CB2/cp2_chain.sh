L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; source $L/e.sh
until grep -q "^PRE6" $L/pre6_C_COMP_1.out; do sleep 3; done
bash $L/cp2_build.sh; X=$KITS/C_COUNTEDPTR_2; cp $X/README.md $L/keep_cp2/README.42; cp $X/VT_ACCEPT.tsv $L/keep_cp2/
rm -rf $X; mkdir -p $X; cp -r $L/w_C_COUNTEDPTR_2/C_COUNTEDPTR_2/. $X/; rm -rf $X/_work; mkdir -p $X/logs; cp $L/w_C_COUNTEDPTR_2/{C_COUNTEDPTR_2.tsv,HAND.tsv} $X/logs/; cp $L/cp2.patch $X/logs/edits.patch; cp $L/keep_cp2/VT_ACCEPT.tsv $X/; cp $L/keep_cp2/README.42 $X/README.md
exec 9> $L/W.lock; flock 9; bash $L/tools/pre6.sh C_COUNTEDPTR_2 $L/w_C_COUNTEDPTR_2
