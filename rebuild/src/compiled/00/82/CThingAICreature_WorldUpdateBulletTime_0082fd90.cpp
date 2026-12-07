// CThingAICreature::WorldUpdateBulletTime() -- bullet-time world update of an AI creature: update its action, run the CThing bullet-time update, then update the animation with the creature's distance from the world's game LOD centre
// Leaf: ?WorldUpdateBulletTime@CThingAICreature@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082FD90, length 108 bytes. Slot 20 of CThingAICreature's vtable 0x0127293C (the CThing slot of
//   WorldUpdateBulletTime 0x004C8BA0).
// Callees: CThingCreatureBase::UpdateAction @ 0x006643C0 (protected), CThing::WorldUpdateBulletTime @ 0x004C8BA0 (direct base call), CThing::GetWorld
//   @ 0x004C7AA0, CWorld's virtual slot 8 GetGameLODCentre (+0x20, C3DVector by value through a hidden pointer), CThingPhysical::PeekPos @
//   0x006A4D00, CThingCreatureBase::UpdateAnimation(float) @ 0x00665860.
// Agent BEH33 (2026-12-07): ported onto the shared headers (the landed WorldUpdate 0x00834760 recipe: GetWorld + CWorld slot 8
//   GetGameLODCentre, `(centre - pos).GetMagnitude()`); retires the BEH32 uUA R522-7 debt. The row-local C3DVector / CCamera / CThingPhysical /
//   CThing / CThingCreatureBase / CThingAICreature models are gone; the override is declared by the add-only CThingAICreature.h opt-in
//   FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATEBULLETTIME, the CThing slot 20 by CThing.h's LOADSINGLE + DRAWABLE branch. The distance is C3DVector.h's
//   FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ GetMagnitude (retail x87 order z, y, x: `fld st(0)` / `fld st(2)` / `fld st(3)`).
#define FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATEBULLETTIME
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"

void CThingAICreature::WorldUpdateBulletTime()
{
    UpdateAction();
    CThing::WorldUpdateBulletTime();
    CWorld& world = GetWorld();
    const C3DVector& pos = PeekPos();
    UpdateAnimation((world.GetGameLODCentre() - pos).GetMagnitude());
}
