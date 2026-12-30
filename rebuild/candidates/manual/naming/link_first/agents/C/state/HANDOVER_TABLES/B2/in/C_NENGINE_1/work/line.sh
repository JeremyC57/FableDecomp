# line.sh: build line of C_NENGINE_1 at BASEREF, under build.lock; stops at the first fault
export BASEREF=${BASEREF:?}; S0=SCRATCH; K=C_NENGINE_1; L=$S0/lanes/CD2; T="106 rows of the ability, village, appearance, camera and decal code use the shared classes"
exec 7>$S0/lanes/build.lock; flock 7
[ $(df -m / | awk 'END{print $4}') -ge 2500 ] || { echo "STOP disk"; df -m / | tail -1; exit 1; }
bash $L/tools/chain_hdr.sh $K "$T" > $L/$K.chain.log 2>&1; grep -q "^CHAINDONE $K" $L/$K.chain.log || { echo "STOP chain"; tail -8 $L/$K.chain.log; exit 1; }
I=$L/in/$K; for d in $L/b/$K $S0/codex_review/kits/$K; do grep -qF "$(cut -f2-4 $I/TABLE_ADD.tsv)" $d/TABLE_CHANGES.tsv || cat $I/TABLE_ADD.tsv >> $d/TABLE_CHANGES.tsv; grep -vFf <(sed 's/$/\t/' $I/DROP.txt | sed 's/\\t/\t/') $d/EXPECTED_MOVES.tsv > $d/em.tmp; mv $d/em.tmp $d/EXPECTED_MOVES.tsv; done   # dead binding taken away; two builder lines out (standing answer b)
bash $L/ne1/st6t.sh $K || { echo "STOP st6t"; exit 1; }   # gate step 6 with the kit's own tables applied, as the gate does it
grep " STOP" $L/$K.step6.txt && { echo "STOP step 6"; exit 1; }
for d in $S0/codex_review/kits/$K $L/b/$K; do diff $L/in/$K/OPTION_S.tsv $d/OPTION_S.tsv > /dev/null 2>&1 || echo "OPTION_S differs in $d"; done
df -m / | tail -1; bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; grep "STOP\|PREBDONE" $L/$K.pb.log; echo LINEDONE
