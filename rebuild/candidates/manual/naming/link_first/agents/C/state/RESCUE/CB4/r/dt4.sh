S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t
until grep -q DT3DONE $L/r/deftab3.q.out; do sleep 10; done
for r in $(ls $L/in/C_DEFTAB_4/src | sed 's/.cpp//'); do while [ "$(cut -d. -f1 /proc/loadavg)" -gt 18 ]; do sleep 10; done; nice -n 19 bash $L/r/qx.sh C_DEFTAB_4 $r; done > $L/r/deftab4.q.out 2>&1
echo DT4DONE >> $L/r/deftab4.q.out
