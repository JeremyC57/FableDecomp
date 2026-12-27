# wgate_w.sh KIT : the full gate in the other root path wt_cb2 (kits with ?A0x names are gated from two root paths)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; cd $W; K=$1; X=$KITS/$K
exec 9> $L/W.lock; flock 9     # a build of mine in W ends first
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C || exit 1
bash $S/lanes/CB2/tools/cenfull.sh $W || { echo "STOPPED $1 census/cache has a gap"; exit 1; }
h=$(git log -1 --format=%h); echo "== $K at $h $(date +%T)"; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
bash $D/land_check.sh $L/run_${K}_w > $L/$K.w.land_check.log 2>&1; echo "rc $?"; tail -4 $L/$K.w.land_check.log
sed "s#$S#\$S#g" $L/$K.w.land_check.log > $X/logs/land_check_path1.log; echo "$K $h" >> $L/gated_at.txt; grep -q "KIT_${K}_GATES_PASS" $X/logs/land_check_path1.log && echo "$h" > $X/logs/GATED_AT_path1.txt
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
grep -q "KIT_${K}_GATES_PASS" $X/logs/land_check_path1.log && echo "PASSED $K $h path1 wt_cb2" || echo "STOPPED $K"
rm -f $L/wgate.$K
