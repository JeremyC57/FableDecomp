// CAIStateGroup_IdleAtHome::InitCreaturePosition() -- place the creature next to its home building.
// Leaf: ?InitCreaturePosition@CAIStateGroup_IdleAtHome@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917330, length 69 bytes, `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 twice (the inline GetHomeBuilding, CThingAICreature +0x168),
//   CThingCreatureBase::AutoPlaceNearBuilding(const CThingBuilding*, float) @ 0x00666EF0 (radius 3.0).
// NF561 (2026-11-30, NF554-1 slot-named row, slot 3 of vftable 0x01289A10): onto engine/CAIStateGroup_IdleAtHome.h
//   (FABLE_RETAIL_CAISTATEGROUP_IDLEATHOME_VIRTUAL_MODEL declares the protected virtual InitCreaturePosition, slot 3) as the landed siblings
//   0x00917320 / 0x00917300; Ego_r.pdb / FableWin.pdb ?InitCreaturePosition@CAIStateGroup_IdleAtHome@@MAE_NXZ. Second check (NF542-2): the
//   Ego_r twin 0x0093ABF0 calls GetPItem, GetPItem, AutoPlaceNearBuilding (`ret`), FableWin's 0x02BAEAD0 GetCreature, GetHomeBuilding x2,
//   AutoPlaceNearBuilding; slot 13 (0x00917300, `ret 8`) of the same vftable is agree_pdb.
//   Shape: the `&&` gives the full-register `mov eax,1` / `xor eax,eax` exits; the object expression of the placer is evaluated first (esi),
//   so the argument's GetCreature() reuses it. Was the row-local long-returning ?InitCreaturePosition@CAIStateGroup_IdleAtHome@@QAEJXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_IDLEATHOME_VIRTUAL_MODEL
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_IdleAtHome.h"
#include "engine/CAIBrain.h"

bool CAIStateGroup_IdleAtHome::InitCreaturePosition()
{
    return GetCreature().GetHomeBuilding() && GetCreature().AutoPlaceNearBuilding(GetCreature().GetHomeBuilding(), 3.0f);
}
