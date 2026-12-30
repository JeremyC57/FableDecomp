S=SCRATCH; cd $S/lanes/CD2/n2
until mkdir $S/swarm/tickets/lane4 2>/dev/null; do sleep 20; done; echo C_NSOUND_2 > $S/swarm/tickets/lane4/KIT; echo GOT $(date)
bash run.sh trial; rm $S/swarm/tickets/lane4/KIT; rmdir $S/swarm/tickets/lane4; echo T4DONE $(date)
