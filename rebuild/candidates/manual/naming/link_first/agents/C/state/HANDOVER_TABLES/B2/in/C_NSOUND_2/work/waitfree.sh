until grep -q "LANE 4 FREE" SCRATCH/swarm/go4/C_NSOUND_2 2>/dev/null; do sleep 60; done; cat SCRATCH/swarm/go4/C_NSOUND_2; tail -3 SCRATCH/swarm/yes/C_NSOUND_2.txt
