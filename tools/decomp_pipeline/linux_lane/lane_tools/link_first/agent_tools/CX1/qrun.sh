#!/bin/bash
# qrun.sh (CX1d): wait for PID $1 (if given), then run kits listed in kits/QUEUE.txt one at a time (bg.sh), popping each line; output kits/qrun.out
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
[ -n "$1" ] && while kill -0 $1 2>/dev/null; do sleep 30; done
while true; do K=$(head -1 kits/QUEUE.txt 2>/dev/null); [ -n "$K" ] || break; sed -i 1d kits/QUEUE.txt
  echo "##### $K $(date +%T)"; bash tools/bg.sh $K; done; echo QRUN_EMPTY $(date +%T)
