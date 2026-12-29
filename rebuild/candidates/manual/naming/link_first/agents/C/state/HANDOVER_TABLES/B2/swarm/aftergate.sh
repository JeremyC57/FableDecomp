# aftergate.sh KIT FULLSHA [LANES]: main only; when the gate of KIT has ended, the census tree goes to the head, then the given lanes when their tickets are free (never a lane where a kit is being prepared for a build)
S=SCRATCH; k=$1; h=$2; shift 2; while pgrep -f "gate1.sh $k" >/dev/null; do sleep 10; done
bash $S/swarm/moveheads.sh $h c; for l in "$@"; do bash $S/swarm/moveheads.sh $h $l & done; wait
