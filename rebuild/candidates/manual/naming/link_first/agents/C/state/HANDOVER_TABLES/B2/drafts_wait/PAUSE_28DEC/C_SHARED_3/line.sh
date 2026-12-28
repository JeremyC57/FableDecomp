# line.sh: build line of C_SHARED_3 at BASEREF, under build.lock; stops at the first fault
export BASEREF=${BASEREF:?}; S0=$S; K=C_SHARED_3; L=$S0/lanes/CD2; T="iterators of the shop maps and two list functions get their own names"
exec 7>$S0/lanes/build.lock; flock 7
[ $(df -m / | awk 'END{print $4}') -ge 6000 ] || { echo "STOP disk"; df -m / | tail -1; exit 1; }
bash $L/tools/chain_hdr.sh $K "$T" > $L/$K.chain.log 2>&1; grep -q "^CHAINDONE $K" $L/$K.chain.log || { echo "STOP chain"; tail -8 $L/$K.chain.log; exit 1; }
grep " STOP" $L/$K.step6.txt && { echo "STOP step 6"; exit 1; }
for d in $S0/codex_review/kits/$K $L/b/$K; do diff $L/in/$K/OPTION_S.tsv $d/OPTION_S.tsv > /dev/null 2>&1 || echo "OPTION_S differs in $d"; done
df -m / | tail -1; bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; grep "STOP\|PREBDONE" $L/$K.pb.log; echo LINEDONE
