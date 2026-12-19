#!/bin/bash
# queue.sh PID KIT... : wait for PID to exit, then run_kits.sh KIT...
cd /tmp/claude-0/s/998039617953/scratchpad/p9_lf3
while kill -0 $1 2>/dev/null; do sleep 30; done; shift
exec bash tools/run_kits.sh "$@"
