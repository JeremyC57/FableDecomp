// CAIStateGroup_TavernKeeper::InitStateGroup(const CWorld&, CThingAICreature&) -- caches the walk speed and resets the stock state of the creature's shop
// Leaf: ?InitStateGroup@CAIStateGroup_TavernKeeper@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009685C0, length 144 bytes; slot 13 of the class table 0x0128CD50. Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
// Callees: the creature's virtual slot 79 (+0x13C), CThingCreatureBase::GetMaxWalkingSpeed(const C3DVector&); CVectorMap::LowerBound 0x0040F020 (inside CThing::GetTC, component
//   0x90 TCI_SHOP_KEEPER); CTCShopKeeper::GetShopTC 0x00798F50 (twice: test, then use); CTCShop::SetStockState 0x00773C00.
// Class (account C, 2026-12-26): engine/CAIStateGroup_TavernKeeper.h with the class's own virtual functions; before, a local class held it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_VIRTUAL_MODEL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_TavernKeeper.h"

void CAIStateGroup_TavernKeeper::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    C3DVector direction(0.0f, 0.0f, 0.0f);
    AverageWalkSpeed = GetCreature().GetMaxWalkingSpeed(direction);
    CTCShopKeeper* shopKeeper;
    if (GetCreature().GetTC(&shopKeeper) && shopKeeper->GetShopTC() != 0)
        shopKeeper->GetShopTC()->SetStockState(CTCShop::STOCKED_YES);
}
