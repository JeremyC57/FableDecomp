# bp.sh KIT PTLOG GROUPTEXT: waits for PTDONE in PTLOG, then chain_hdr.sh and preb.sh of the kit (heavy lock held)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; K=$1; KITS_=/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits
while ! grep -q PTDONE $L/r/$2; do sleep 3; done
exec 8> $L/heavy.lock; flock 8
nice -n 10 bash $L/tools/chain_hdr.sh $K "$3" > $L/$K.chain.log 2>&1
if [ "$(wc -l < $KITS_/$K/LEFT.tsv)" -gt 1 ]; then echo "LEFT_ROWS $(tail -n +2 $KITS_/$K/LEFT.tsv | cut -f1 | sort -u | tr "\n" " ")" >> $L/$K.chain.log; echo "BPDONE LEFT" >> $L/$K.chain.log; exit 0; fi   # a row the build left out: the kit is not complete
grep -q CHAINDONE $L/$K.chain.log && nice -n 10 bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1
if grep -q "CHAIN_STOP tracker" $L/$K.preb.txt; then (source $L/cb.sh; python3 $L/tools/movfix.py $K) > $L/$K.mov.log 2>&1 && nice -n 10 bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; fi   # tracker lines corrected by cause only; anything unexplained stops here
echo BPDONE >> $L/$K.chain.log
