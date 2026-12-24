# wgate.sh KIT : full gate in the worktree wt_research; run THROUGH gate_slot.sh, so the kit is installed on the newest origin/FullDecomp only when the slot is held
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r.sh; cd $W; K=$1; X=$KITS/$K
exec 9> $L/R.lock; flock 9     # a build of mine in W ends first
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp || exit 1
h=$(git log -1 --format=%h); echo "== $K at $h $(date +%T)"; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
bash $D/land_check.sh $L/run_$K > $L/$K.land_check.log 2>&1; echo "rc $?"; tail -4 $L/$K.land_check.log
sed "s#$S#\$S#g" $L/$K.land_check.log > $X/logs/land_check.log; echo "$K $h" >> $L/gated_at.txt
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
grep -q "KIT_${K}_GATES_PASS" $X/logs/land_check.log && echo "PASSED $K $h" || echo "STOPPED $K"
rm -f $L/wgate.$K
