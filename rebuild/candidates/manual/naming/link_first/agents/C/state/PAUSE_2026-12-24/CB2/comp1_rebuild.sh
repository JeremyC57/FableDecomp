export CB2_ENV=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r.sh; source $CB2_ENV
until grep -q LBDONE $L/lb_build.out; do sleep 3; done
bash $L/tools/mktab.sh C_COMP_1 $L/w_C_COMP_1 $L/comp1_all.txt $L/comp_ren.txt $L/comp_pairs.tsv $L/comp1b.patch > $L/C_COMP_1.build.log 2>&1
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out; echo COMPDONE
