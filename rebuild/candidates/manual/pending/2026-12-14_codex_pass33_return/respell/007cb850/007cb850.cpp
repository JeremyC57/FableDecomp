#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
// Leaf: ?SetItemAsPickedUp@CTCHeroReceiveItems@@QAEXJ@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_PICKEDUP
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_PICKEDUPITEMS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCHeroReceiveItems.h"
#include "stlport/fable_algorithm.h"

void CTCHeroReceiveItems::SetItemAsPickedUp(long item)
{
    if (std::find(PickedUpItems.begin(), PickedUpItems.end(), item)==PickedUpItems.end())
        PickedUpItems.push_back(item);
}
