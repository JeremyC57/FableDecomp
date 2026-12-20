#!/bin/bash
# qwait.sh (CX1d): wait until the newest census final_refresh*.log ends in FINAL_OK and no census final.sh runs, then start qrun.sh
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
while :; do f=$(ls -t $S/census/final_refresh*.log | head -1); if tail -1 $f | grep -q FINAL_OK && ! pgrep -f "census/final.sh" >/dev/null; then break; fi; sleep 60; done
echo "CENSUS_OK $(tail -1 $f) $(date +%T)" >> kits/qrun.out
while pgrep -f "build_only.sh CX1_" >/dev/null; do sleep 30; done
exec bash tools/qrun.sh
