# gwhen.sh KIT AFTER : KIT's gate as soon as gates.out holds "PASSED AFTER"
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
until grep -q "^PASSED $2 " $L/gates.out; do sleep 5; done; exec bash $L/tools/gq.sh $1
