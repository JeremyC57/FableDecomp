# pre.sh ENVFILE KIT [full]: install the kit in $W, run the pre-check or (full) the full gate through the slot, copy the log back, reset the tree
source $1; cd $W; K=$2; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; rm -rf $D; mkdir -p $D; (cd $KITS/$K && tar cf - .) | tar xf - -C $D; mkdir -p $D/logs $KITS/$K/logs; OUT=$L/run_$K
if [ "$3" = full ]; then LOG=land_check.log; CMD="bash $S/gate_slot.sh nice -n 10 bash $D/land_check.sh $OUT"; git rev-parse HEAD > $KITS/$K/logs/GATED_AT.txt; else LOG=precheck.log; CMD="nice -n 10 bash $D/land_check.sh $OUT"; export LAND_PRE=1; fi
$CMD > $L/$K.$LOG 2>&1; echo "$K $LOG rc $?"; tail -2 $L/$K.$LOG
sed "s#$S#\$S#g" $L/$K.$LOG > $KITS/$K/logs/$LOG
if [ "$3" != full ] && python3 $L/tools/witonly.py $K $L/$K.precheck.log; then   # steps 4, 4c, 4d with the kit applied, before the slot is taken (CB1's step4.sh)
  export S L W KITS FABLE_EXE; rm -rf $L/st4; nice -n 10 bash $L/tools/step4.sh $K $L/st4 > $L/$K.step4.txt 2>&1; grep -E "STOP4|step4 regrade" $L/$K.step4.txt; rm -rf $L/st4
  grep -q STOP4 $L/$K.step4.txt && echo "STEP4 STOP $K" || echo "KIT_${K}_PRECHECK_PASS"; fi
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
