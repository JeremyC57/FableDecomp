# run.sh ROW... : trials one row at a time, only while the load is under 16.5 and at most one gate runs
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; N=$L/r/C_MODETAB_2; . $L/e.sh; cd $S/wt_cb2_h; : > $N/try.out
for a in "$@"; do
 while [ $(awk '{print int($1*2)}' /proc/loadavg) -gt 33 ] || [ $(pgrep -fc "kit/land_check.sh") -gt 5 ]; do sleep 5; done
 TT=wt_cb2_h XF="-IZ:$N/inc" nice -n 19 bash $L/tools/try1.sh C_MODETAB_2 $a >> $N/try.out 2>&1
done; echo TRY_DONE >> $N/try.out
