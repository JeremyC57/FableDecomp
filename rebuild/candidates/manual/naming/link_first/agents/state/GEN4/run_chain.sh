#!/bin/bash
# run_chain.sh WORKDIR TDIR CAND : GEN4 step 1 chain (GEN3 run_t8.sh) on a candidate table, run from WORKDIR (VSLOT_ROWS / AGENT_ROWS land there)
source $S/gen4/env.sh
export IDX=$S/gen4/idx_new/idx.pkl SYMMAP=$MAP CAND=$3
cd $1; TD=$2; mkdir -p $TD; [ -f $TD/RECLASS.tsv ] || cp $S/gen3/t8/RECLASS.tsv $TD/
echo START $(date +%T) HEAD $(git -C $W rev-parse --short=10 HEAD) CAND $CAND
T=$S/gen4/tools
nice -n 10 python3 $T/tmatch.py $TD && echo TMATCH_DONE $(date +%T) && \
nice -n 10 python3 $T/step2.py $TD && echo STEP2_DONE && \
nice -n 10 python3 $T/classify.py $TD && echo CLASSIFY_DONE $(date +%T) && \
nice -n 10 python3 $T/xref.py $TD && echo XREF_DONE && \
nice -n 10 python3 $T/stems2.py $TD $TD/FAMILY_STEMS2.new.tsv && echo STEMS_DONE $(date +%T) && \
nice -n 10 python3 $T/typed_callee.py $TD && nice -n 10 python3 $T/callee_scan.py $TD && nice -n 10 python3 $T/vslot_rows.py VSLOT_ROWS.tsv && \
AGENT_OUT=AGENT_ROWS.tsv python3 $T/agent_rows.py $TD && python3 $T/owned.py $TD/CLASSES.tsv $TD/OWNED_NOW.tsv && echo POST_DONE
echo EXIT $? $(date +%T)
