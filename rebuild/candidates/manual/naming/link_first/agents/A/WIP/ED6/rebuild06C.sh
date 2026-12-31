#!/bin/bash
# rebuild06C.sh : redo.sh 06C on the snapshot, then the kit build in wt_ed2
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; SN=$S/lanes/ED2/snap
ED6W=$SN W=$SN nice -n 10 bash $S/keep/ED6/redo.sh 06C > $S/keep/ED6/redo_06C.log 2>&1
grep -q 'REDO END' $S/keep/ED6/redo_06C.log && grep -q 'patch applies' $S/keep/ED6/redo_06C.log || { echo "REDO STOP"; exit 1; }
rm -f $S/lanes/ED2/kit_C_ONE_06C/extra/TABLE_CHANGES.tsv $S/lanes/ED2/kit_C_ONE_06C/extra/EXPECTED_MOVES.tsv
bash $S/keep/ED6/buildonly06C.sh
