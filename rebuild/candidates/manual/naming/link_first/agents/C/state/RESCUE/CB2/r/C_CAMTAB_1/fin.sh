cd /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; . /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; export L
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/hk.sh C_CAMTAB_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/hk.out 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/vt6.sh C_CAMTAB_1 0056e2d0 0056e2f0 0084fcf0 008500b0 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/vt6.run 2>&1
TT=wt_cb2_h bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/ktest.sh C_CAMTAB_1 0056e2d0 0084fcf0 008500b0 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/kt3.log 2>&1
rm -f /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/cmp/{0056e2d0,0056e2f0,0084fcf0,008500b0}.new.*
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/copychk.sh C_CAMTAB_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/copychk.txt 2>&1
echo FIN_DONE >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/copychk.txt
