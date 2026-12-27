#!/bin/bash
# chain_rest.sh KIT: the steps of chain.sh after its pre-check, for a kit whose pre-check waits for a tool of account A; the pre-check itself is made again later
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $W || exit 1
c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
c; bash $L/t/afterpre.sh $N > $L/pm/ap_$N.out 2>&1; cut -c1-220 $L/pm/ap_$N.out
c; cp -r $KITS/$N/stage/. $W/; TREE=$W bash $L/t/step7b.sh $N $L/s56_$N $L/s56_$N/b7 | cut -c1-300; c
export LT=$W/tools/decomp_pipeline/linux_lane/lane_tools; mkdir -p $L/v12/flat_$N; find $L/v12/flat_$N -name "*.obj" -type l -delete; for a in $(cat $KITS/$N/rows.txt); do ln -sfn $L/s56_$N/lv/${a:0:2}/${a:2:2}/$a/$a.obj $L/v12/flat_$N/$a.obj; done
cp -r $KITS/$N/stage/. $W/; git status --porcelain | wc -l; OWNERS=$KITS/$N/OWNERS.tsv python3 $S/research/vtown.py $L/v12/flat_$N $(cat $KITS/$N/rows.txt) > $L/pm/vtown_$N.out 2>&1; tail -n 3 $L/pm/vtown_$N.out | cut -c1-200; grep -c BAD $L/pm/vtown_$N.out
S=$S python3 $S/research/access.py $N $L/v12/flat_$N/ | tail -n 4 | cut -c1-220; c; echo "CHAIN END $N"
