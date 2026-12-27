#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_WORKBASE_CTOR_DECL
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_WorkBase.h"
template<> inline CAIStateGroup_WorkBase<CAIStateGroupBase>::CAIStateGroup_WorkBase() { }
#include "engine/CAIStateGroup_BuyFromSeller.h"
#pragma optimize("", on)
#pragma inline_depth(1)
CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller()
    : FrameLastBought(0)
{
}
