#!/bin/bash
# gate.sh KIT : reset $W to origin/FullDecomp, place $FABLE_KITS_OUT/KIT under pending/2026-12-20_b2/, run the shared land_check through
# the gate slot (nice 10). Log: $S/p9_b2/gate/KIT.log; run folder $S/p9_b2/gate/KIT. On pass, copies the scrubbed log into the kit.
source "${B_ENV:?set B_ENV to the producer env file}"; K=$1; G=$S/p9_b2/gate; mkdir -p $G
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD || { echo checkout failed; exit 3; }
BASE=$(git -C $W rev-parse --short=10 HEAD)
P=$W/rebuild/candidates/manual/pending/2026-12-20_b2; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
cd $W && $FABLE_GATE_SLOT nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/$K > $G/$K.log 2>&1
rc=$?; echo "rc=$rc base=$BASE"; tail -3 $G/$K.log
if tail -1 $G/$K.log | grep -q "KIT_${K}_GATES_PASS"; then
  mkdir -p $FABLE_KITS_OUT/$K/logs
  sed "s#/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad#\$S#g; s#/tmp/claude-0/s/990992108023/scratchpad#\$S#g" $G/$K.log > $FABLE_KITS_OUT/$K/logs/land_check.log
  echo $BASE > $FABLE_KITS_OUT/$K/logs/GATED_AT.txt
  sed -i "s/Gated at __GATED__/Gated at $BASE/; s/__GATED__/$BASE/g" $FABLE_KITS_OUT/$K/README.md
  python3 $S/p9_b2/tools/fresh.py $FABLE_KITS_OUT/$K
fi
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
echo GATE_DONE $K
