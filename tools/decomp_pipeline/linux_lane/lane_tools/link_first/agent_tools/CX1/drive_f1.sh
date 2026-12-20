#!/bin/bash
# drive_f1.sh (CX1f): one serial driver for wt_cx1: run kits/QUEUE.txt now (qrun.sh), then wait for MTYPEHDR_1 at tip and run MTYPE_1
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
bash tools/qrun.sh
while true; do git -C $S/wt_cx1 fetch -q origin FullDecomp 2>/dev/null
  git -C $S/wt_cx1 show origin/FullDecomp:rebuild/include/engine/CMediaType.h 2>/dev/null | grep -q FABLE_RETAIL_CMEDIATYPE_SET && break
  [ -s kits/QUEUE.txt ] && bash tools/qrun.sh; sleep 300; done
echo "MTYPEHDR landed $(date +%T) $(git -C $S/wt_cx1 rev-parse --short origin/FullDecomp)"; echo CX1_MTYPE_1 >> kits/QUEUE.txt; bash tools/qrun.sh
