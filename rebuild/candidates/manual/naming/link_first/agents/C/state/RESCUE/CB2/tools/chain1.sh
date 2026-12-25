# chain1.sh : after the running pre6 of C_R3PLAIN_1 in wt_cb2, build the kits of queue.txt (STOP line taken out when it starts)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
while pgrep -f "tools/pre6.sh C_R3PLAIN_1 " > /dev/null; do sleep 3; done
exec bash $L/q.sh
