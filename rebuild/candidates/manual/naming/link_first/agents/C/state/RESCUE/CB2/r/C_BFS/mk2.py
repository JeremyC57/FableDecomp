import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_BFS/'
H='''// trial
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_INLINE_CTOR
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_WorkBase.h"
%s#include "engine/CAIStateGroup_BuyFromSeller.h"
#pragma inline_depth()
#pragma optimize("", on)
CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller()
    : FrameLastBought(0)
{
}
%s'''
V={'c':('#pragma inline_depth(1)\n','#pragma optimize("s", on)\n'),'d':('#pragma inline_depth(1)\n','#pragma optimize("s", on)\n#pragma inline_depth(0)\n'),'e':('#pragma inline_depth(0)\n','#pragma optimize("s", on)\n')}
for n,x in V.items():
    os.makedirs(R+'v_'+n,exist_ok=True); open(R+'v_'+n+'/00919a40.cpp','w').write(H%x)
