export CB2_ENV=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r.sh; source $CB2_ENV
until grep -q "^PRE6" $L/pre6_C_COUNTEDPTR_2.out; do sleep 3; done
exec 9> $L/R.lock; flock 9
bash $L/tools/mktab.sh C_COMP_1 $L/w_C_COMP_1 $L/comp1c_all.txt $L/comp1c_ren.txt $L/comp1c_pairs.tsv $L/comp1c.patch > $L/C_COMP_1.build.log 2>&1
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out; tail -1 $L/C_COMP_1.build.log
X=$KITS/C_COMP_1; mkdir -p $L/keep_comp1b; cp $X/README.md $L/keep_comp1b/
rm -rf $X; mkdir -p $X; cp -r $L/w_C_COMP_1/C_COMP_1/. $X/; rm -rf $X/_work; mkdir -p $X/logs; cp $L/w_C_COMP_1/{C_COMP_1.tsv,HAND.tsv} $X/logs/; cp $L/comp1c.patch $X/logs/edits.patch
cp $L/keep_comp1b/README.md $X/; cp $L/keep_comp1/VT_ACCEPT.tsv $X/; cp $L/keep_comp1/logs/vt_* $X/logs/; [ -f $L/comp1c_book.tsv ] && cp $L/comp1c_book.tsv $X/NOHOME_BOOK.tsv
bash $L/tools/pre6.sh C_COMP_1 $L/w_C_COMP_1
