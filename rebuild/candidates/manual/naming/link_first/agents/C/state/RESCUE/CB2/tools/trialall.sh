# trialall.sh KIT N OUT : all rows of r/KIT/in.txt compiled again by trn19.sh in groups of N (one group per lock); results joined in r/KIT/OUT, last line TRIALALL_DONE
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; N=$2; O=$L/r/$K/$3; cd $S/wt_cb2_h; . $L/e_g.sh; export L S FABLE_EXE; : > $O; i=0
while read -r g; do i=$((i+1)); flock $S/lanes/trial.lock nice -n 15 bash $L/r/trn19.sh $K $3.p$i $g > $O.log 2>&1; cat $L/r/$K/$3.p$i >> $O; done < <(tr -s ' \n' '\n' < $L/r/$K/in.txt | xargs -n $N)
echo TRIALALL_DONE >> $O
