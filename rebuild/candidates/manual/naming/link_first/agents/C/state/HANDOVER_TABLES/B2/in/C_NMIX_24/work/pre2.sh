# pre2.sh: the expected moves into the built kit, the pre-check once more under the build lock, then the closing checks
S=SCRATCH; L=$S/lanes/CD2; K=C_NMIX_24; cd $L; cp x24/expected.tsv in/$K/EXPECTED_ADD.tsv
for d in $L/b/$K $S/codex_review/kits/$K; do (head -1 $d/EXPECTED_MOVES.tsv; awk -F'\t' 'FNR==1&&/^address/{next} {x[$1]=$0} END{for(k in x) print x[k]}' $d/EXPECTED_MOVES.tsv $L/in/$K/EXPECTED_ADD.tsv | sort) > $d/em.tmp && mv $d/em.tmp $d/EXPECTED_MOVES.tsv; wc -l $d/EXPECTED_MOVES.tsv; done
export BASEREF=$(cat x24/base.txt); exec 7>$S/lanes/build.lock; flock 7
[ $(df -m / | awk 'END{print $4}') -ge 2500 ] || { echo "STOP disk"; exit 1; }
nice -n 10 bash tools/preb.sh $K > $K.pb.log 2>&1; flock -u 7; grep "STOP\|PREBDONE\|PRECHECK" $K.pb.log
grep -q PRECHECK_PASS $K.pb.log && ! grep -q "STOP" $K.pb.log && grep -q "^PREBDONE" $K.pb.log || { echo "NOT CLEAN"; exit 1; }
bash d4/ct2.sh $K $L/x24 > x24/ct2.log 2>&1; tail -12 x24/ct2.log | cut -c1-300
nice -n 10 bash x24/fin.sh > x24/fin.log 2>&1; tail -80 x24/fin.log | cut -c1-220; echo PRE2DONE
