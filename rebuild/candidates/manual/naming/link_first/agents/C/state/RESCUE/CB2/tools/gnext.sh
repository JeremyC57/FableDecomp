# gnext.sh KIT AFTER : starts KIT's gate when the gate of AFTER has ended with PASSED; ends without a start when AFTER stopped
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
while :; do t=$(tail -1 $L/gates.out); case "$t" in "PASSED $2 "*) exec bash $L/tools/gq.sh $1;; "STOPPED $2"*) echo "GNEXT not started: $t" >> $L/gates.out; exit;; esac; sleep 5; done
