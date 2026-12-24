# gates.sh KIT... : full gates one after the other; each on the newest origin/FullDecomp; stops at the first kit that does not pass
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh
for k in "$@"; do
 while [ -e $L/wgate.$k ]; do sleep 30; done   # this kit has its gate in W (wgate.sh)
 grep -qs "KIT_${k}_GATES_PASS" $KITS/$k/logs/land_check.log && { echo "PASSED BEFORE $k"; continue; }
 git -C ${W}_g checkout -q -- . ; git -C ${W}_g checkout -q --detach origin/FullDecomp || exit 1
 h=$(git -C ${W}_g log -1 --format=%h); echo "== $k at $h $(date +%T)"
 bash $L/tools/gate.sh $KITS/$k full; echo "$k $h" >> $L/gated_at.txt
 grep -q "KIT_${k}_GATES_PASS" $KITS/$k/logs/land_check.log && echo "PASSED $k $h" || { echo "STOPPED $k"; exit 1; }
done
echo ALLGATES
