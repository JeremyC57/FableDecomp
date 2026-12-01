#!/usr/bin/env bash
# job_g1.sh: item 1 first grade of the two new rows (witness501s grade_src, overlay = HEADERS), sequential.
B=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37
L1='??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z'
L2='??0?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@1@@Z'
$B/tools/job_gsrc.sh i1n 0064f659 $B/rows/i1/0064f659.cpp "$L1" $B/HEADERS/rebuild/include
$B/tools/job_gsrc.sh i1n 00655b33 $B/rows/i1/00655b33.cpp "$L2" $B/HEADERS/rebuild/include
echo JOBDONE > $B/work/g1.done
