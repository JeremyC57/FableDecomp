cd /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; . /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; export L
for K in C_ACTION_7 C_ACTION_3 C_ACTION_2 C_ACTION_8 C_ACTION_9 C_ACTION_10; do R=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/$K
python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/newspell.py $K > $R/newspell.txt 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/copychk.sh $K > $R/copychk.txt 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/prekit.sh $K > $R/prekit.txt 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/acc.sh $K > $R/access.txt 2>&1
python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/g1.py $K > $R/g1.txt 2>&1
echo "$K done $(date +%T)" >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/later.out
done
echo LATER_DONE >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/later.out
