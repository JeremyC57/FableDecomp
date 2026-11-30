#!/usr/bin/env bash
# job_i1.sh: item 1, after HEAD 41b73bb142. Sequential: HEAD objects (no overlay) of 0x0043B570 and the definer-link census rows,
# the new 0x0043B570 object (overlay), strict vland HEAD (root_head) v new (root_new), then equiv_check closure real + token.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28; R=/home/user/FableDecomp/rebuild/src/compiled
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; unset FABLE_HDR_OVERLAY
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
$A/tools/job_obj.sh $A/work/obj_h1 - 0043b570=$R/00/43/CPlayerGui_CPlayerGui_0043b570.cpp 0043fcf0=$R/00/43/stdListbase_Listbase_0043fcf0.cpp 00a01c10=$R/00/a0/CBaseIntelligentPointer_CBaseIntelligentPointer_00a01c10.cpp 00442d50=$R/00/44/NPlayerGuiCDrawDamage_GCDrawDamageNPlayerGuiQAEPAXIZ_00442d50.cpp 00442e60=$R/00/44/NPlayerGuiCDrawHighlightingTargetingCursor_scalardeletingdestructor_00442e60.cpp 00443840=$R/00/44/CCountedPointer_DeleteData_00443840.cpp 00443930=$R/00/44/CCountedPointer_DeleteData_00443930.cpp
$A/tools/job_obj.sh $A/work/obj_n1 $A/HEADERS/rebuild/include 0043b570=$A/rows/i1/0043b570.cpp
timeout 900 python3 -I -B $A/tools/mkpair.py $A/work/pay_i1 0043b570=$A/rows/i1/0043b570.cpp > $A/work/mkpair_i1.log 2>&1
ROOTDIR=$A/work/root_head bash $A/tools/grade.sh $A/work/pay_i1/head $A/work/g_i1/head 0043b570
ROOTDIR=$A/work/root_new bash $A/tools/grade.sh $A/work/pay_i1/new $A/work/g_i1/new 0043b570
E=$A/tools/equiv_check.py
timeout 900 python3 -I -B $E $A/work/inc_headm $A/work/inc_new $A/evidence/i1/equiv_real.tsv $A/work/clos_i1.txt > $A/evidence/i1/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $A/work/inc_headm $A/work/inc_tok $A/evidence/i1/equiv_tok.tsv $A/work/clos_i1.txt > $A/evidence/i1/equiv_tok.log 2>&1
echo JOBDONE > $A/work/i1.done
