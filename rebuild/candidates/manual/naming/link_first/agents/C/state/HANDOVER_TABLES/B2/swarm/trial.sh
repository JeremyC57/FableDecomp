#!/bin/bash
# trial.sh COMMAND ARGS..: runs a lane 3 trial in one of two places (trial.lock, trial3b.lock), nice 19; waits for the first free one
S=SCRATCH/lanes
exec 8>$S/trial3b.lock 9>$S/trial.lock
while :; do flock -n 8 && { exec 9>&-; break; }; flock -n 9 && { exec 8>&-; break; }; sleep 1; done
nice -n 19 "$@"
