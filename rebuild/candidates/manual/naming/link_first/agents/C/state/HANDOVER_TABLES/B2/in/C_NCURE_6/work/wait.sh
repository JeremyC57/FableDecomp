# waits: PIN has 14c03fe52b, lane 3 ticket free, an answer behind the 19:57 entry; prints what is there
S=SCRATCH; Y=$S/swarm/yes/C_NCURE_6.txt; n0=$1; e=$((SECONDS+${2:-6600}))
while [ $SECONDS -lt $e ]; do
 a=0;b=0;c=0; git -C /home/user/FableDecomp merge-base --is-ancestor 14c03fe52b $(cat $S/lanes/CB3/sh2/PIN) 2>/dev/null && a=1; [ -d $S/swarm/tickets/lane3 ] || b=1; [ $(wc -l < $Y) -gt $n0 ] && c=1
 [ $a$b$c = 111 ] && { echo READY; break; }; [ -n "$3" ] && [ $c = 1 ] && { echo ANSWER; break; }; sleep 20; done
echo "pin $a free $b answer $c $(cat $S/lanes/CB3/sh2/PIN) $(date +%T)"; tail -n +$((n0+1)) $Y
