#!/bin/bash
# wait_idle.sh [max_seconds]: exit 0 once no kit is landing (no land_followon / land_check / fin.sh child of the queue) and the main clone is clean; exit 1 on timeout (never fall through into an action).
max=${1:-1500}; t=0
while :; do
  if ! pgrep -f "land_followon.sh|coordinator/kit/land_check.sh|/fin.sh" >/dev/null && [ -z "$(git -C /home/user/FableDecomp status --porcelain)" ]; then
    sleep 5
    if ! pgrep -f "land_followon.sh|coordinator/kit/land_check.sh|/fin.sh" >/dev/null && [ -z "$(git -C /home/user/FableDecomp status --porcelain)" ]; then exit 0; fi
  fi
  [ $t -ge $max ] && { echo "wait_idle: timeout"; exit 1; }
  sleep 10; t=$((t+10))
done
