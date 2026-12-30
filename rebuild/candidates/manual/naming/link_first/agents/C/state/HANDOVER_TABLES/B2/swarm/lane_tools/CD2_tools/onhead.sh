# onhead.sh KIT HEAD: the finished kit once more through the pre-check with the orphan check on a newer head (nothing in the kit changes; the test log is kept)
S=SCRATCH; L=$S/lanes/CD2; K=$1; H=$(git -C $S/wt_gen rev-parse $2); D=$S/codex_review/kits/$K; cd $L
exec 7>$S/lanes/build.lock; flock 7; [ $(df -m / | awk 'END{print $4}') -ge 6000 ] || { echo "STOP disk"; exit 1; }
bash tools/shas.sh $K | tail -1; cp $D/logs/kit_tests.log $L/$K.tests.keep; cp $L/$K.pb.log $L/$K.pb.keep; cp $L/$K.preb.txt $L/$K.preb.keep
BASEREF=$H nice -n 10 bash tools/preb.sh $K > $L/$K.onhead.log 2>&1; cp $L/$K.tests.keep $D/logs/kit_tests.log; cp $L/$K.pb.keep $L/$K.pb.log; cp $L/$K.preb.keep $L/$K.preb.txt; bash tools/shas.sh $K | tail -1
grep "^base\|STOP\|PRECHECK\|3d OK\|PREBDONE\|clashes,\|7b OK\|KIT_TESTS" $L/$K.onhead.log | cut -c1-220; echo ONHEADDONE $K ${H:0:10}
