# repack.sh: pack of C_ONE_11 in wt_cb1. Ends REPACKEND
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1; X=$S/swarm/kitwork/C_ONE_11; . $L/v12/one11/envr.sh; unset BASEREF BT; renice -n 19 $$ >/dev/null
bash $X/packh.sh C_ONE_11 $S/wt_cb1 > $X/packb.out 2>&1; tail -3 $X/packb.out | cut -c1-250
echo "REPACKEND $(date +%T)"
