#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/fz2/env.sh; cd $S/fz2
TINST_WORK=tinst_head nice -n 10 python3 tools/tinst.py $1 $2 > $2.log 2>&1; echo TINST_DONE >> $2.log
