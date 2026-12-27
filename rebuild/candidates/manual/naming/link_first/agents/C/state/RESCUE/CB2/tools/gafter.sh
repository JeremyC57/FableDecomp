# gafter.sh KIT : KIT's gate from the beginning once its running pre-check has ended with PRE6 OK
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
while :; do t=$(tail -1 $L/bk_$1.out); case "$t" in "PRE6 OK $1"*) exec bash $L/tools/gq.sh $1;; *STOP*) echo "GAFTER not started: $t" >> $L/gates.out; exit;; esac; sleep 5; done
