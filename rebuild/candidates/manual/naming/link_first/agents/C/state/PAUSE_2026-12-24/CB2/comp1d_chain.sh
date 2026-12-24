export CB2_ENV=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r.sh; source $CB2_ENV

exec 9> $L/R.lock; flock 9
bash $L/tools/mktab.sh C_COMP_1 $L/w_C_COMP_1 $L/comp1d_all.txt $L/comp1d_ren.txt $L/comp1d_pairs.tsv $L/comp1d.patch > $L/C_COMP_1.build.log 2>&1
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out; tail -1 $L/C_COMP_1.build.log
X=$KITS/C_COMP_1; 
rm -rf $X; mkdir -p $X; cp -r $L/w_C_COMP_1/C_COMP_1/. $X/; rm -rf $X/_work; mkdir -p $X/logs; cp $L/w_C_COMP_1/{C_COMP_1.tsv,HAND.tsv} $X/logs/; cp $L/comp1d.patch $X/logs/edits.patch
cp $L/keep_comp1b/README.md $X/; cp $L/keep_comp1/VT_ACCEPT.tsv $X/; cp $L/keep_comp1/logs/vt_* $X/logs/; [ -f $L/comp1d_book.tsv ] && cp $L/comp1d_book.tsv $X/NOHOME_BOOK.tsv
bash $L/tools/pre6.sh C_COMP_1 $L/w_C_COMP_1
