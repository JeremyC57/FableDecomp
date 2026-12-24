source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh
until grep -q ALLDONE3 $L/run3.out; do sleep 3; done
bash $L/tools/one.sh C_COUNTEDPTR_2 $L/ptr/k2.txt
echo ALLDONE4
