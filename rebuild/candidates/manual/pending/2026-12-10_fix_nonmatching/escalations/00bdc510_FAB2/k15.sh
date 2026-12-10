#!/bin/bash
# k15.sh <src.cpp>: kind-15 temp allocations of UpdateForeground with source lines (no grade)
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentFAB2; t=$(basename $1 .cpp)
( cd $A/tools/sched && env FABLE_ROOT=$S/w23/wt_BEH69 FABLE_HDR_OVERLAY=$A/HDR C2PRIO_RUNS=$A/x/c2runs/k_$t timeout 600 python3 host.py $A/tools/il/symlog2.py $1 $A/x/c2p/k_$t.json >/dev/null 2>&1 )
python3 $A/tools/il/k15lines.py $A/x/c2p/k_$t.json ${2:-90}
rm -rf $A/x/c2runs/k_$t $A/x/c2p/k_$t.json
