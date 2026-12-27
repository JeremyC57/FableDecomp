S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t
while [ "$(grep -c SAME $L/r/deftab.q.out)" -lt 53 ] && pgrep -f "qx.sh C_DEFTAB_1" >/dev/null; do sleep 5; done; sleep 3
rm -f $L/q/engine/*
for r in $(ls $L/in/C_DEFTAB_2/src | sed 's/.cpp//'); do while [ "$(cut -d. -f1 /proc/loadavg)" -gt 18 ]; do sleep 10; done; nice -n 19 bash $L/r/qx.sh C_DEFTAB_2 $r; done > $L/r/deftab2.q.out 2>&1
echo DT2DONE >> $L/r/deftab2.q.out
