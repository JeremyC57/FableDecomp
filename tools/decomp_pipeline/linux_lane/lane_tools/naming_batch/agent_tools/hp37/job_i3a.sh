#!/usr/bin/env bash
# job_i3a.sh: item 3 first grades (no overlay: the HP27 headers are in the repo), then HEAD grades, then objects HEAD / new.
B=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37; R=/home/user/FableDecomp/rebuild/src/compiled
D='??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z'
H='??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z'
LB='??0?$_List_base@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE@ABV?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@1@@Z'
$B/tools/job_gsrc.sh i3n 0064d3da $B/rows/i3/0064d3da.cpp "$D"
$B/tools/job_gsrc.sh i3n 006542a4 $B/rows/i3/006542a4.cpp "$H"
$B/tools/job_gsrc.sh i3n 00655b18 $B/rows/i3/00655b18.cpp "$LB"
$B/tools/job_gsrc.sh i3h 0064d3da $R/00/64/NPlayerGuiCDrawDamage_CDrawDamage_0064d3da.cpp '??0CDrawDamage@@QAE@PAVCPlayerGui@@PAX@Z'
$B/tools/job_gsrc.sh i3h 006542a4 $R/00/65/NPlayerGuiCDrawHighlightingTargetingCursor_CDrawHighlightingTargetingCursor_006542a4.cpp '??0CDrawHighlightingTargetingCursor@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z'
$B/tools/job_gsrc.sh i3h 00655b18 $R/00/65/global_stdlistallocatesentinel0x14_00655b18.cpp '?std_list_allocate_sentinel_0x14@@YIPAPAXPAPAXPAX1@Z'
$B/tools/job_obj.sh $B/work/obj_n3 - 0064d3da=$B/rows/i3/0064d3da.cpp 006542a4=$B/rows/i3/006542a4.cpp 00655b18=$B/rows/i3/00655b18.cpp
$B/tools/job_obj.sh $B/work/obj_h3 - 0064d3da=$R/00/64/NPlayerGuiCDrawDamage_CDrawDamage_0064d3da.cpp 006542a4=$R/00/65/NPlayerGuiCDrawHighlightingTargetingCursor_CDrawHighlightingTargetingCursor_006542a4.cpp 00655b18=$R/00/65/global_stdlistallocatesentinel0x14_00655b18.cpp
echo JOBDONE > $B/work/i3a.done
