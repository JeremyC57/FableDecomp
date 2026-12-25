# qa.sh KIT ROWSFILE: q.sh of each row at nice 19, waits while my own pre-check runs; output r/KIT.qa.tsv
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; cd /tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t; [ -n "$3" ] || : > $L/r/$1.qa.tsv
for r in $(cat $2); do while pgrep -f "CB4/tools/(preb|sd_cb|gates_t|post_cb|chain_hdr|presha)" > /dev/null; do sleep 10; done; nice -n 19 bash $L/tools/q.sh $1 $r 2>&1 | grep "SAME\|DIFF\|FAIL\|callee\|LEN" >> $L/r/$1.qa.tsv; done; echo QADONE >> $L/r/$1.qa.tsv
