// CAIStateGroup_TavernKeeper::IsStillValid() const -- valid while both the pub and the bar are alive
// Leaf: ?IsStillValid@CAIStateGroup_TavernKeeper@@MBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009681E0, length 77 bytes (+ int3 padding), `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, four times (PPub +0x24 then PBar +0x1c): the inlined IS_THING_ALIVE fetches
//   the item twice (null test, then the dead bit).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 5 of vftable 0x0128CD50): onto engine/CAIStateGroup_TavernKeeper.h
//   (FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_VIRTUAL_MODEL declares the protected virtual const IsStillValid, slot 5) as the landed sibling
//   0x00968190; Ego_r.pdb / FableWin.pdb ?IsStillValid@CAIStateGroup_TavernKeeper@@MBE_NXZ. Second check (NF542-2): the Ego_r twin 0x0098CC90
//   calls GetPItem four times (`ret`), FableWin's 0x02C45B60 calls IS_THING_ALIVE<CIntelligentPointer<CThingBuilding> > then
//   IS_THING_ALIVE<CIntelligentPointer<CThingObject> >: the pub first, then the bar. The model branch keeps the intelligent pointers as
//   opaque 8-byte members, so they are read through the shared CIntelligentPointer class (the landed 0x00902CDC idiom).
//   Was the row-local public non-virtual ?IsStillValid@CAIStateGroup_TavernKeeper@@QBE_NXZ.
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
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_TavernKeeper.h"

bool CAIStateGroup_TavernKeeper::IsStillValid() const
{
    return IS_THING_ALIVE(*(const CIntelligentPointer<CThingBuilding>*)PPub) && IS_THING_ALIVE(*(const CIntelligentPointer<CThingObject>*)PBar);
}
