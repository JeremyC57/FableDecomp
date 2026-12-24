source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh
until grep -q ALLDONE $L/run2.out; do sleep 3; done
bash $L/tools/one.sh C_COUNTEDPTR_2 $L/ptr/k2.txt
bash $L/tools/one.sh C_LOCALBODIES_1 $L/lb_rows.txt $L/tools/apply_c6.py
bash $L/tools/one.sh C_STLOPTIN_1 $L/stl_rows.txt $L/tools/apply_c6.py
echo ALLDONE3
