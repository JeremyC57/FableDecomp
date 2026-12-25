source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
sleep 0; while pgrep -f "kit_tests.py C_BANK_CLASS_1" >/dev/null; do sleep 5; done
bash $L/t/xttp.sh $W $L/k/C_FILLN_1.patch C_FILLN_1 $(cat $L/v12/C_FILLN_1.lst) > $L/v12/fn/tests.log 2>&1
