#!/bin/bash
# drive_f3.sh (CX1f): wait until origin/FullDecomp has CX1_CODAQHDR_1 (CCodaBufferQueue.h FABLE_RETAIL_CCODABUFFERQUEUE_SDK), then build+gate CX1_CODAQ_1
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
while true; do git -C $S/wt_cx1 fetch -q origin FullDecomp 2>/dev/null
  git -C $S/wt_cx1 show origin/FullDecomp:rebuild/include/engine/CCodaBufferQueue.h 2>/dev/null | grep -q FABLE_RETAIL_CCODABUFFERQUEUE_SDK && break; sleep 300; done
echo "CODAQHDR_1 landed $(date +%T) $(git -C $S/wt_cx1 rev-parse --short origin/FullDecomp)"; bash tools/bg.sh CX1_CODAQ_1
