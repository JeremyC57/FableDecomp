#!/bin/bash
# landwait.sh KIT : ends when origin/FullDecomp-C has "KIT landed" in its subjects (main fetches; this only reads)
S=/tmp/claude-0/s/912842151751/scratchpad
for i in $(seq 1 115); do
  git -C $S/wt_cb2_h log origin/FullDecomp-C -60 --format=%s | grep -q "$1 landed" && { echo "LANDED $1 $(git -C $S/wt_cb2_h rev-parse --short=10 origin/FullDecomp-C)"; exit 0; }
  sleep 15
done; echo "NOT YET $1"
