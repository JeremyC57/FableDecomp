#!/bin/bash
# drive_f2.sh (CX1f): wait until origin/FullDecomp has CODASRCQ_1's opt-in (CCodaSource.h FABLE_RETAIL_CCODASOURCE_QUEUE_API) and the
# CODASRCQ_1 row text (0x00C437C0 = CCodaSource::FlushQueue), then build+gate CX1_CODAQ_1 (bg.sh), then any kits/QUEUE.txt lines
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_cx1
while true; do git -C $S/wt_cx1 fetch -q origin FullDecomp 2>/dev/null
  git -C $S/wt_cx1 show origin/FullDecomp:rebuild/include/engine/CCodaSource.h 2>/dev/null | grep -q FABLE_RETAIL_CCODASOURCE_QUEUE_API &&
  f=$(git -C $S/wt_cx1 ls-tree -r --name-only origin/FullDecomp rebuild/src/compiled/00/c4 | grep "_00c437c0.cpp$"); git -C $S/wt_cx1 show "origin/FullDecomp:$f" 2>/dev/null | grep -q "CCodaSource::FlushQueue()" && break
  sleep 300; done
echo "CODASRCQ_1 landed $(date +%T) $(git -C $S/wt_cx1 rev-parse --short origin/FullDecomp)"; echo CX1_CODAQ_1 >> kits/QUEUE.txt; bash tools/qrun.sh
