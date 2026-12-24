# rkall.sh KIT: rk2 and rk3 after rk1 (waits for it)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; while ! grep -qE '^RK1 (done|STOP)' $L/r/$2; do sleep 2; done; bash $L/tools/rk2.sh $1; bash $L/tools/rk3.sh $1; echo ALL >> $L/r/$2
