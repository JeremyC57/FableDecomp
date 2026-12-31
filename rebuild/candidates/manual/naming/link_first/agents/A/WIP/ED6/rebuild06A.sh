#!/bin/bash
# rebuild06A.sh : redo.sh 06A on the snapshot, then the kit build in wt_ed2
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; SN=$S/lanes/ED2/snap
ED6W=$SN W=$SN nice -n 10 bash $S/keep/ED6/redo.sh 06A > $S/keep/ED6/redo_06A.log 2>&1
grep -q 'REDO END' $S/keep/ED6/redo_06A.log && grep -q 'patch applies' $S/keep/ED6/redo_06A.log || { echo "REDO STOP"; exit 1; }
unset ED6W W; bash $S/keep/ED2/build.sh C_ONE_06A $S/lanes/ED2/kit_C_ONE_06A/edits.patch --headers --kit-id C_ONE_06A
