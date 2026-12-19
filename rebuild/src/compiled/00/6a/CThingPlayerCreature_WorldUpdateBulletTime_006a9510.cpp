// CThingPlayerCreature::WorldUpdateBulletTime() -- in bullet time the player creature still runs its full world update
// Leaf: ?WorldUpdateBulletTime@CThingPlayerCreature@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A9510, 5 bytes `mov eax,[ecx] ; jmp [eax+4Ch]` (+ int3 padding), thiscall; no direct callers.
// Identity: slot 20 of CThingPlayerCreature's vtable 0x012457FC (CThing slot 20 WorldUpdateBulletTime; slot 19 = 0x006AD9D0, the landed
// CThingPlayerCreature::WorldUpdate, is the +0x4C the jump goes through); Ego_r.pdb + FableWin.pdb ?WorldUpdateBulletTime@CThingPlayerCreature@@UAEXXZ.
// Slot alignment (Ego_r / FableWin vtables of .?AVCThingPlayerCreature@@): the debug tables carry the editor-only CThingPhysical
// GetPropertiesStruct / SetFromPropertiesStruct (debug 16 / 17) and CThingPlayerCreature::EditWorldUpdate (debug 23) that retail lacks, so retail
// slot N is debug N+2 up to slot 20 and N+3 after it: retail 18 ValidateThing 0x004C7470 = debug 20, 19 WorldUpdate 0x006AD9D0 = debug 21,
// 20 (this row) = debug 22 ?WorldUpdateBulletTime@CThingPlayerCreature@@UAEXXZ, 21 RenderUpdate 0x004C7460 = debug 24, 22 IsEntitySerialisable
// 0x004C7870 = debug 25 (4/4 neighbours agree). The unshifted lookup (debug slot 20, ValidateThing) is the 93 v 96 length mismatch.
// Shape: the virtual call of WorldUpdate() (its bool result dropped) as a tail jump. Header opt-in FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATEBULLETTIME;
// the rest of the opt-ins as the landed WorldUpdate row 0x006AD9D0.
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATEBULLETTIME
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATEWEAPONTRAILS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CLOOKDEF
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCLook.h"
#include "engine/CTCWeaponTrail.h"
void CThingPlayerCreature::WorldUpdateBulletTime()
{
    WorldUpdate();
}
