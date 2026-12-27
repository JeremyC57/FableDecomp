S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t
until grep -q DT2DONE $L/r/deftab2.q.out; do sleep 10; done
python3 $L/r/dt3gen.py > $L/r/dt3gen.out 2>&1
for r in $(ls $L/in/C_DEFTAB_3/src | sed 's/.cpp//'); do while [ "$(cut -d. -f1 /proc/loadavg)" -gt 18 ]; do sleep 10; done; nice -n 19 bash $L/r/qx.sh C_DEFTAB_3 $r; done > $L/r/deftab3.q.out 2>&1
echo DT3DONE >> $L/r/deftab3.q.out
