# line.sh: the build line of C_CTCTAB_2, only after the coordinator's word. Logs under the names that fill.py and finkit.sh read. Stops at the first fault; the README step (finkit.sh) is run by hand after reading the logs
S0=/tmp/claude-0/s/912842151751/scratchpad; K=C_CTCTAB_2; T="class tables of the door, the shop, the hero stats, the targeting base and 19 more components"; L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CD2
bash $L/d2/clash.sh $K || exit 1; grep "^   00" $L/d2/out/clash.txt | grep -v "HEAD had it: strong" && { echo "STOP clash"; exit 1; }; grep -q " 0 clashes," $L/d2/out/sd6b.txt || { echo "STOP 6b"; exit 1; }
bash $L/tools/chain_hdr.sh $K "$T" > $L/$K.chain.log 2>&1; grep -q "^CHAINDONE $K" $L/$K.chain.log || { echo "STOP chain"; tail -5 $L/$K.chain.log; exit 1; }
grep " STOP" $L/$K.step6.txt && { echo "STOP step 6"; exit 1; }
python3 $L/d2/expect.py || { echo "STOP expect"; exit 1; }; cp $L/in/$K/OPEN_CALLERS.tsv $S0/codex_review/kits/$K/; cp $L/in/$K/OPEN_CALLERS.tsv $L/b/$K/
bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; grep "STOP\|PREBDONE" $L/$K.pb.log; echo LINEDONE
