# later.sh: header proofs and table checks of later kits, one after another, only while no gate/pre-check of mine runs and the load is under 14
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4
w(){ until [ "$(cut -d. -f1 /proc/loadavg)" -lt 14 ] && ! pgrep -f "CB4/tools/(bp|gates_t|post_cb|preb|chain_hdr)" >/dev/null; do sleep 30; done; }
for x in "$@"; do w; nice -n 19 bash $L/r/${x%%:*}.sh ${x#*:} > $L/r/later_${x%%:*}_${x#*:}.out 2>&1; done
