#!/bin/bash
# gate_slot.sh CMD...: run CMD (an agent gate or tools replay) holding one of two gate slots, waiting until one is free.
# Three agents share 4 cores with the landing queue and census deltas: at most two agent gates run at once.
S=/tmp/claude-0/s/998039617953/scratchpad
while true; do
  for k in 1 2; do
    exec {fd}>$S/.gate_slot.$k
    if flock -n $fd; then echo "[gate_slot] slot $k $(date -u +%T) $*" >&2; "$@"; rc=$?; flock -u $fd; exit $rc; fi
    exec {fd}>&-
  done
  sleep 30
done
