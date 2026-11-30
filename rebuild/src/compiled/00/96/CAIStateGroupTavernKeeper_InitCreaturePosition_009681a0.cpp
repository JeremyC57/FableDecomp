// CAIStateGroup_TavernKeeper::InitCreaturePosition() -- place the keeper beside the pub when the state is runnable
// Leaf: ?InitCreaturePosition@CAIStateGroup_TavernKeeper@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009681A0, length 56 bytes (+ int3 padding), `ret`.
// Callees: virtual slot 11 (+0x2c, IsRunnable) on this, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PPub +0x24),
//   CThingCreatureBase::AutoPlaceNearBuilding(const CThingBuilding*, float) @ 0x00666EF0 (radius 5.0).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 3 of vftable 0x0128CD50; the catalog's CAIStateGroup_PrepareMeal prefix is not a fold:
//   only TavernKeeper's vftable holds 0x009681A0): onto engine/CAIStateGroup_TavernKeeper.h (FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_VIRTUAL_MODEL
//   declares the protected virtual InitCreaturePosition, slot 3) as the landed sibling 0x00968190; Ego_r.pdb / FableWin.pdb
//   ?InitCreaturePosition@CAIStateGroup_TavernKeeper@@MAE_NXZ. Second check (NF542-2): the Ego_r twin 0x0098CC50 makes an indirect call, then
//   GetPItem, then AutoPlaceNearBuilding (`ret`), as FableWin's 0x02C45BC0 (IsRunnable, Get, GetCreature, AutoPlaceNearBuilding).
//   Shape: the int-typed `&&` gives the full-register `mov eax,1` / `xor eax,eax` exits (the PDB bool return; Ego_r's twin has the same exits).
//   Was the row-local long-returning ?InitCreaturePosition@CAIStateGroup_TavernKeeper@@QAEJXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_VIRTUAL_MODEL
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
#include "engine/CAIBrain.h"

bool CAIStateGroup_TavernKeeper::InitCreaturePosition()
{
    return IsRunnable() && GetCreature().AutoPlaceNearBuilding(((const CIntelligentPointer<CThingBuilding>*)PPub)->Get(), 5.0f);
}
