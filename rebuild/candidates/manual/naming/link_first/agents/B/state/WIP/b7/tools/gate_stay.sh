#!/bin/bash
# gate_stay.sh KIT BASEKITS : gate.sh for a kit that lands after BASEKITS: runs in wt2 (own clone, push address no_push) on its HEAD, a throwaway commit of FullDecomp + BASEKITS (tools2/throw.sh)
source /opt/fable_lane/p9_b7/env2; export GATE_JOBS=2; K=$1; G=$S/p9_b7/gate; mkdir -p $G
[ "$(git -C $W remote get-url --push origin)" = no_push ] || { echo STOP push address; exit 1; }
git -C $W log -1 --format=%s | grep -q "^THROWAWAY .* $2$" || { echo "STOP base is not the throwaway commit of $2"; exit 1; }
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs naming
BASE="$(git -C $W rev-parse --short=10 HEAD~1) + $2"
P=$W/rebuild/candidates/manual/pending/2026-12-22_b7; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
cd $W && $FABLE_GATE_SLOT nice -n 10 bash $LT/coordinator/kit/land_check.sh $P/$K $G/$K > $G/$K.log 2>&1
rc=$?; echo "rc=$rc base=$BASE"; tail -3 $G/$K.log
if tail -1 $G/$K.log | grep -q "KIT_${K}_GATES_PASS"; then
  mkdir -p $FABLE_KITS_OUT/$K/logs
  sed -e "s#$W#\$W#g" -e "s#$S/#\$S/#g" $G/$K.log > $FABLE_KITS_OUT/$K/logs/land_check.log
  echo "$BASE" > $FABLE_KITS_OUT/$K/logs/GATED_AT.txt
  sed -i "s/Gated at __GATED__/Gated at $BASE/; s/__GATED__/$BASE/g" $FABLE_KITS_OUT/$K/README.md
fi
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs naming
echo GATE_DONE $K
