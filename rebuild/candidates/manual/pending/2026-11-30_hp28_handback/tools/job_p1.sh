#!/usr/bin/env bash
# job_p1.sh: item 1 probes: HEAD 0x0043B570 (no overlay), then v1 (ctor decls only) and v3 (+ list base dtor decl) with the overlay.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28; R=/home/user/FableDecomp/rebuild/src/compiled
$A/tools/job_obj.sh $A/work/obj_head - 0043b570=$R/00/43/CPlayerGui_CPlayerGui_0043b570.cpp
$A/tools/job_obj.sh $A/work/obj_p1 $A/HEADERS/rebuild/include v1=$A/rows/i1/v1_0043b570.cpp v3=$A/rows/i1/v3_0043b570.cpp
echo JOBDONE > $A/work/p1.done
