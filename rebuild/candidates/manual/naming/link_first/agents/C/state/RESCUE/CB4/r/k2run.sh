L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; rm -rf $L/r/C_R3PLAIN_2/{cmp,o_head,o_new}
( bash $L/tools/rk1.sh C_R3PLAIN_2 $L/in/C_R3PLAIN_2/rows.txt $L/r/C_R3PLAIN_2.w > $L/r/k2.log 2>&1 ) & bash $L/tools/rkall.sh C_R3PLAIN_2 k2.log > $L/r/k2all.log 2>&1; wait
