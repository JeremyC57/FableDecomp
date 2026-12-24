# cq.sh PID: after PID ends, chain.sh for each line KIT|GROUPTEXT|NOTES|ROWFILE of $L/cq.txt in order (ROWFILE: rows for a private census cache made at the tree's head first); lines may be added while it runs; `END` stops it. One build at a time.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/t.sh; while kill -0 $1 2>/dev/null; do sleep 10; done; n=1
while true; do l=$(sed -n ${n}p $L/cq.txt); [ -z "$l" ] && { sleep 20; continue; }; [ "$l" = END ] && break; IFS='|' read -r K G N R <<< "$l"; n=$((n+1)); echo "START $K $(date +%H:%M)"
 unset FC; if [ -n "$R" ]; then cd $W; git checkout -q -- .; git checkout -q --detach origin/FullDecomp; bash $L/tools/pcache.sh $R > $L/$K.pcache.log 2>&1; tail -1 $L/$K.pcache.log; export FC=$L/cs/census/cache; fi
 bash $L/tools/chain.sh $K "$G" $N > $L/$K.chain.log 2>&1; tail -1 $L/$K.chain.log; done
