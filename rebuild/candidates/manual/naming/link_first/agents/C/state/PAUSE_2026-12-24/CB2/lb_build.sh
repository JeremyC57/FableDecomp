source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh
while pgrep -f "[w]t_research.*respell_batch.py build" >/dev/null; do sleep 5; done
APPLY=$L/tools/apply_lb35.py bash $L/tools/mkkit.sh C_LOCALBODIES_1 $L/w_C_LOCALBODIES_1 $(cat $L/lb35.txt)
cd $W; git checkout -q -- rebuild; git clean -fdq rebuild tools ghidra_out; echo LBDONE $?
