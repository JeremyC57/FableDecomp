#!/bin/bash
# gate.sh KIT : reset $W to origin/FullDecomp, place $FABLE_KITS_OUT/KIT under pending/2026-12-22_b6/, run the shared land_check through
# the gate slot (nice 10). Log: $S/p9_b6/gate/KIT.log; run folder $S/p9_b6/gate/KIT. On pass, copies the scrubbed log into the kit.
export GATE_JOBS=2; source /opt/fable_lane/p9_b6.env; K=$1; G=$S/p9_b6/gate; mkdir -p $G
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD || { echo checkout failed; exit 3; }
BASE=$(git -C $W rev-parse --short=10 HEAD)
sk=$(SELFKEEP_REPO=$S/wt_b6 python3 -I $S/sr/selfkeep.py $K); echo "$sk"; echo "$sk" | grep -q ' hits 0$' || { echo "STOP selfkeep (gate not run)"; echo GATE_DONE $K; exit 4; }
P=$W/rebuild/candidates/manual/pending/2026-12-22_b6; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
cd $W && $FABLE_GATE_SLOT nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/$K > $G/$K.log 2>&1
rc=$?; echo "rc=$rc base=$BASE"; tail -3 $G/$K.log
if tail -1 $G/$K.log | grep -q "KIT_${K}_GATES_PASS"; then
  mkdir -p $FABLE_KITS_OUT/$K/logs
  sed -e "s#$S/#\$S/#g" -e "s#$W#\$W#g" $G/$K.log > $FABLE_KITS_OUT/$K/logs/land_check.log
  echo $BASE > $FABLE_KITS_OUT/$K/logs/GATED_AT.txt
  sed -i "s/Gated at __GATED__/Gated at $BASE/; s/__GATED__/$BASE/g" $FABLE_KITS_OUT/$K/README.md
  python3 $S/p9_b6/tools/fresh.py $FABLE_KITS_OUT/$K
fi
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
echo GATE_DONE $K
