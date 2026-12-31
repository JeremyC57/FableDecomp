#!/bin/bash
# chain.sh KIT: waits for the end of build_check.sh KIT (CHECKED), then moves.sh and the pre-check again, afterpre.sh, step 7b, vtown.py, access.py; ends CHAIN END. W must not be touched before.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $W || exit 1
c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
while ! grep -q "^CHECKED\|BUILD_FAILED" $L/bc_$N.log; do sleep 4; done; grep -q BUILD_FAILED $L/bc_$N.log && { echo BUILD_FAILED; exit 1; }
tail -n 2 $L/ac_$N.log | cut -c1-200; tail -n 1 $L/$N.precheck.log
if grep -q "CHAIN_STOP tracker" $L/$N.precheck.log; then grep -a "^MOVE" $L/$N.precheck.log | cut -c1-160 | awk -F'\t' '{print $3,$5}' | sort | uniq -c; bash $L/v12/one03/t/moves.sh $N | tail -n 1; fi
c; git log ${BASEREF:-origin/FullDecomp-C}..HEAD --oneline | cat; python3 $L/v12/one03/t/mirror.py $KITS/$N $W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N; bash $L/v12/one03/t/gate.sh pre $N; tail -n 1 $L/$N.precheck.log | grep -q PRECHECK_PASS || { echo "PRE STOP"; exit 1; }
c; bash $L/v12/one03/t/afterpre.sh $N > $L/pm/ap_$N.out 2>&1; cut -c1-220 $L/pm/ap_$N.out
c; cp -r $KITS/$N/stage/. $W/; TREE=$W bash $L/v12/one03/t/step7b.sh $N $L/s56_$N $L/s56_$N/b7 | cut -c1-300; c
export LT=$W/tools/decomp_pipeline/linux_lane/lane_tools; mkdir -p $L/v12/flat_$N; find $L/v12/flat_$N -name "*.obj" -type l -delete; for a in $(cat $KITS/$N/rows.txt); do ln -sfn $L/s56_$N/lv/${a:0:2}/${a:2:2}/$a/$a.obj $L/v12/flat_$N/$a.obj; done
cp -r $KITS/$N/stage/. $W/; git status --porcelain | wc -l; OWNERS=$KITS/$N/OWNERS.tsv python3 $S/research/vtown.py $L/v12/flat_$N $(cat $KITS/$N/rows.txt) > $L/pm/vtown_$N.out 2>&1; tail -n 3 $L/pm/vtown_$N.out | cut -c1-200; grep -c BAD $L/pm/vtown_$N.out
S=$S python3 $S/research/access.py $N $L/v12/flat_$N/ | tail -n 4 | cut -c1-220; c; echo "CHAIN END $N"
