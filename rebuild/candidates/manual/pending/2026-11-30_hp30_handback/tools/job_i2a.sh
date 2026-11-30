#!/usr/bin/env bash
# job_i2a.sh: item 2 first grades: new sources (overlay HEADERS) then HEAD sources (no overlay), witness501s grade_src; objects for objcmp.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30; OV=$B/HEADERS/rebuild/include
R=/home/user/FableDecomp/rebuild/src/compiled
$B/tools/job_gsrc.sh i2n 00431e30 $B/rows/i2/00431e30.cpp '?GetSizeofClass@CFrontEndDef@@UAEKXZ' $OV
$B/tools/job_gsrc.sh i2n 0046c294 $B/rows/i2/0046c294.cpp '?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z' $OV
$B/tools/job_gsrc.sh i2h 00431e30 $R/00/43/CFrontEndDef_GetSizeofClass_00431e30.cpp '?GetSizeofClass@CFrontEndDef@@QAEHXZ'
$B/tools/job_gsrc.sh i2h 0046c294 $R/00/46/CObjectFamilyDef_Transfer_0046c294.cpp '?Transfer@CObjectFamilyDef@@QAEXPAVCPersistContext@@@Z'
$B/tools/job_obj.sh $B/work/obj_n2 $OV 00431e30=$B/rows/i2/00431e30.cpp 0046c294=$B/rows/i2/0046c294.cpp
$B/tools/job_obj.sh $B/work/obj_h2 - 00431e30=$R/00/43/CFrontEndDef_GetSizeofClass_00431e30.cpp 0046c294=$R/00/46/CObjectFamilyDef_Transfer_0046c294.cpp
echo JOBDONE > $B/work/i2a.done
