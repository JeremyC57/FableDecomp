S=SCRATCH; e=$((SECONDS+${1:-590}))
while [ $SECONDS -lt $e ]; do
 if grep -q '^C_NMIX_17	' $S/swarm/BUILT.tsv && [ ! -d $S/swarm/tickets/lane3 ] && git -C /home/user/FableDecomp merge-base --is-ancestor 6c6de5e9b0 $(cat $S/lanes/CB3/sh2/PIN); then echo READY; break; fi; sleep 10; done
echo "$(date +%T) $(cat $S/lanes/CB3/sh2/PIN | cut -c1-10) ticket $(cat $S/swarm/tickets/lane3/KIT 2>/dev/null) $(grep NMIX_17 $S/swarm/BUILT.tsv)"
