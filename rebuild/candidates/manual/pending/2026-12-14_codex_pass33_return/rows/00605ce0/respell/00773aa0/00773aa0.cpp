// Leaf: ?IsShopKeeperAvailable@CTCShop@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_AVAILABLE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#include "engine/CThingCreatureBase.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/ThingAlive.h"

bool CTCShop::IsShopKeeperAvailable() const
{
    CTCShopKeeper* shopKeeper;
    return StockState == STOCKED_YES && IS_THING_ALIVE(PShopKeeper) &&
           PShopKeeper->GetTC(&shopKeeper) && shopKeeper->GetRepressedOpinions();
}
