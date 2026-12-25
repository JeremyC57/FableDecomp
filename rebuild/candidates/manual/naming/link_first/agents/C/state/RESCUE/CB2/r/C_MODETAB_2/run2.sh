# run2.sh : every e/ row newer than its object, one at a time, waits while the load is above 16.5 or two gates run; stop file: run2.stop
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; N=$L/r/C_MODETAB_2; . $L/e.sh; cd $S/wt_cb2_h; echo RESTART >> $N/try.out
exec 8> $L/heavy.lock; flock 8   # as my one heavy job
for a in $(cat $N/in.txt); do [ $N/e/$a.obj -nt $N/e/$a.cpp ] && continue
 TT=wt_cb2_h XF="-IZ:$N/inc" nice -n 12 bash $L/tools/try1.sh C_MODETAB_2 $a >> $N/try.out 2>&1
done; echo TRY_DONE >> $N/try.out
cd $S/wt_cb2_g; bash $L/r/vt6.sh C_MODETAB_2; bash $N/tabs.sh; echo TABS_DONE >> $N/try.out
