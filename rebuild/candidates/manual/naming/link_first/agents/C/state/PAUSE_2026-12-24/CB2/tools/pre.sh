# pre.sh KITDIR [full] : install the kit in W, run the pre-check (or the full gate through the slot), copy the log back, reset the tree
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W
K=$(basename $1); D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
rm -rf $D; mkdir -p $(dirname $D); rsync -a --exclude _work $1/ $D/ 2>/dev/null || { cp -r $1 $D; rm -rf $D/_work; }
mkdir -p $D/logs; OUT=$L/run_$K
if [ "$2" = full ]; then LOG=land_check.log; CMD="bash $S/gate_slot.sh nice -n 10 bash $D/land_check.sh $OUT"; else LOG=precheck.log; CMD="nice -n 10 bash $D/land_check.sh $OUT"; export LAND_PRE=1; fi
$CMD > $L/$K.$LOG 2>&1; echo "rc $?" ; tail -4 $L/$K.$LOG
sed "s#$S#\$S#g" $L/$K.$LOG > $1/logs/$LOG
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
