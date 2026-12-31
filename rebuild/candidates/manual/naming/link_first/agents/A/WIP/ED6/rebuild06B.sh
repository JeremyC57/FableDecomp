#!/bin/bash
# rebuild06B.sh : redo.sh 06B on the snapshot, then the kit build in wt_ed2
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; SN=$S/lanes/ED2/snap
ED6W=$SN W=$SN nice -n 10 bash $S/keep/ED6/redo.sh 06B > $S/keep/ED6/redo_06B.log 2>&1
grep -q 'REDO END' $S/keep/ED6/redo_06B.log && grep -q 'patch applies' $S/keep/ED6/redo_06B.log || { echo "REDO STOP"; exit 1; }
unset ED6W W; bash $S/keep/ED2/build.sh C_ONE_06B $S/lanes/ED2/kit_C_ONE_06B/edits.patch --headers --kit-id C_ONE_06B
