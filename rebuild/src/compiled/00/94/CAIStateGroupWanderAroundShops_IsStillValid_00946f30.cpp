// CAIStateGroup_WanderAroundShops::IsStillValid() const -- valid during work hours while the chosen shop and the pretty thing in it are alive
// Leaf: ?IsStillValid@CAIStateGroup_WanderAroundShops@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946F30, 86 bytes, `ret`; vtable 0x0128BE4C slot 5.
// NF562 (2026-12-01, NF554 slot-named row): was the non-virtual ?IsStillValid@CAIStateGroup_WanderAroundShops@@QBE_NXZ on row-local
//   CAIStateGroupBase / CBaseIntelligentPointer models (GetPItem under the stand-in QAE..CThing spelling); now the override of
//   engine/CAIStateGroup_WanderAroundShops.h (FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS) with CIntelligentPointer<CThing> and
//   IS_THING_ALIVE (engine/ThingAlive.h; the form of the landed 0x0093A890). Self = the slot label, Ego_r.pdb / FableWin.pdb.
//   NF542-2: Ego_r 0x0096B4F0 calls IsInWorkHours then ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ four times, as retail;
//   FableWin 0x02BB9240 calls IsInWorkHours and IS_THING_ALIVE<CIntelligentPointer<CThing> > twice.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_WanderAroundShops.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_WanderAroundShops::IsStillValid() const
{
    return IsInWorkHours() && IS_THING_ALIVE(Shop) && IS_THING_ALIVE(PrettyThing);
}
