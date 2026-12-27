// trial
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_INLINE_CTOR
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_WorkBase.h"
#pragma inline_depth(1)
#include "engine/CAIStateGroup_BuyFromSeller.h"
#pragma inline_depth()
#pragma optimize("", on)
CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller()
    : FrameLastBought(0)
{
}
#pragma optimize("s", on)
#pragma inline_depth(0)
