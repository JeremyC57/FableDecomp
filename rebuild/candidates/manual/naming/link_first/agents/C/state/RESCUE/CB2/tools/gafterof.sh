# gafterof.sh KIT OTHER : KIT's gate from the beginning once OTHER's running pre-check has ended (PRE6 OK or a STOP), whichever result
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
while :; do t=$(tail -1 $L/bk_$2.out); case "$t" in "PRE6 OK $2"*|*STOP*) echo "GAFTEROF $1 starts: $t" >> $L/gates.out; exec bash $L/tools/gq.sh $1;; esac; sleep 5; done
