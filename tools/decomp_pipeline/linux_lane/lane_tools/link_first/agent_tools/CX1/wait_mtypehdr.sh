#!/bin/bash
# wait until origin/FullDecomp has the MTYPEHDR_1 opt-ins, then queue CX1_MTYPE_1 through qrun.sh
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
while true; do git -C $S/wt_cx1 fetch -q origin FullDecomp 2>/dev/null
  git -C $S/wt_cx1 show origin/FullDecomp:rebuild/include/engine/CMediaType.h 2>/dev/null | grep -q FABLE_RETAIL_CMEDIATYPE_SET && break; sleep 300; done
echo "MTYPEHDR landed $(date +%T) $(git -C $S/wt_cx1 rev-parse --short origin/FullDecomp)"; echo CX1_MTYPE_1 >> kits/QUEUE.txt; bash tools/qrun.sh
