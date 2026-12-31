# wgate.sh KIT : full gate in the build gate worktree wt_cb2_g; run THROUGH gate_slot.sh, so the kit is installed on the newest origin/FullDecomp only when the slot is held
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/g.sh; cd $W; K=$1; X=$KITS/$K
exec 9> $L/G.lock; flock 9     # a build of mine in W ends first
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C || exit 1
bash $S/lanes/CB2/tools/cenfull.sh $W || { echo "STOPPED $1 census/cache has a gap"; exit 1; }
h=$(git log -1 --format=%h); echo "== $K at $h $(date +%T)"; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
[ "${GATE_FULL:-0}" = 1 ] || export LAND_BUILDER=1   # owner, 2026-12-30: one full check, at the landing; GATE_FULL=1 = all steps as before
bash $D/land_check.sh $L/run_$K > $L/$K.land_check.log 2>&1; echo "rc $?"; tail -4 $L/$K.land_check.log
sed "s#$S#\$S#g" $L/$K.land_check.log > $X/logs/land_check.log; echo "$K $h" >> $L/gated_at.txt; tail -n 1 $X/logs/land_check.log | grep -qE "^KIT_${K}_(GATES_PASS|BUILDER_PASS [0-9a-f]{40})$" && echo "$h" > $X/logs/GATED_AT.txt
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
tail -n 1 $X/logs/land_check.log | grep -qE "^KIT_${K}_(GATES_PASS|BUILDER_PASS [0-9a-f]{40})$" && echo "PASSED $K $h" || echo "STOPPED $K"
rm -f $L/wgate.$K
