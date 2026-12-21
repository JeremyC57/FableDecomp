#!/bin/bash
# run_tinst2.sh ROWS OUT : LF22 copy of FZ2 tinst.py with the HEAD optimize-pragma policy (TINST_PRAGMA=head), sources to fz2/tinst_head2
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/fz2/env.sh; cd $S/fz2
TINST_R4B=${TINST_R4B:-} TINST_PRAGMA=head TINST_WORK=tinst_head2 nice -n 10 python3 $S/p9_lf22/tinst2.py $1 $2 > $2.log 2>&1; echo TINST_DONE >> $2.log
