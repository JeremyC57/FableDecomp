#!/usr/bin/env bash
# job_i2b.sh: item 2 (with F519-1): grade_src of the three new rows (overlay), then their new objects (ccl, overlay). Sequential.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP26; OV=$W/HEADERS/rebuild/include
$W/tools/job_gsrc.sh i2b 0064e83f $W/rows/i2/0064e83f.cpp '??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z' $OV
$W/tools/job_gsrc.sh i2b 00643de5 $W/rows/i2/00643de5.cpp '?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ' $OV
$W/tools/job_gsrc.sh i2b 00644660 $W/rows/i2/00644660.cpp '?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ' $OV
$W/tools/job_obj.sh $W/work/obj_new2 $OV 0064e83f=$W/rows/i2/0064e83f.cpp 00643de5=$W/rows/i2/00643de5.cpp 00644660=$W/rows/i2/00644660.cpp
echo JOBDONE > $W/work/i2b.done
