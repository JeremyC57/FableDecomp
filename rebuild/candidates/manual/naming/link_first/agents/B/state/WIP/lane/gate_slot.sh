#!/bin/bash
# gate_slot.sh CMD...: run CMD (an agent gate or tools replay) holding one of two gate slots, waiting until one is free.
# Three agents share 4 cores with the landing queue and census deltas: at most two agent gates run at once.
# FIFO (2026-12-21): each waiter takes a ticket; only the two oldest live tickets may try a slot, so a waiter cannot lose every race.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
Q=$S/.gate_q; mkdir -p $Q
t="$(date +%s%N)_$$"; : > $Q/$t; trap 'rm -f $Q/$t' EXIT
while true; do
  for f in $Q/*; do [ -e "$f" ] || continue; p=${f##*_}; kill -0 "$p" 2>/dev/null || rm -f "$f"; done
  if ls $Q | sort | head -2 | grep -qx "$t"; then
    for k in 1 2; do
      exec {fd}>$S/.gate_slot.$k
      if flock -n $fd; then rm -f $Q/$t; echo "[gate_slot] slot $k $(date -u +%T) $*" >&2; "$@"; rc=$?; flock -u $fd; exit $rc; fi
      exec {fd}>&-
    done
  fi
  sleep 15
done
