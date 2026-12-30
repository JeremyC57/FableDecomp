#!/bin/bash
# move3.sh KIT: when KIT has given the ticket of lane 3 back, the lane goes to the branch head
S=SCRATCH
while [ "$(cat $S/swarm/tickets/lane3/KIT 2>/dev/null)" = "$1" ]; do sleep 10; done
bash $S/swarm/moveheads.sh $(git -C /home/user/FableDecomp rev-parse HEAD) 3
