#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCTROPHY_ISMINIGAMEINPROGRESS
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCTrophy.h"
#include "engine/NInventory_CTCInventoryBase.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
void NInventory::CTCInventoryBase::OnItemReturnedToInventory(CThing& item)
{
    UpdateItemStatsForThing(item);
    CTCTrophy* trophy;
    if (item.GetTC(&trophy) && trophy->IsMiniGameInProgress()) {
        item.SetInLimbo(true);
        trophy->EndMinigame();
    } else
        item.Kill(false);
}
