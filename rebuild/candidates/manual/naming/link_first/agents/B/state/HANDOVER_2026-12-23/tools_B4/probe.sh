#!/bin/bash
# probe.sh CMD... : the same single trial slot as sr/flock_probe, but waiting in the kernel's queue instead of polling
exec 9>LANEROOT/sr/.probe1; flock 9; "$@"
