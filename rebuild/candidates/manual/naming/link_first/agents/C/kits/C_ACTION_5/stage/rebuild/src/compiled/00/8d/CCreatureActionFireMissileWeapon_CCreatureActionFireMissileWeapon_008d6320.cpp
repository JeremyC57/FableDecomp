// CCreatureAction_FireMissileWeapon::CCreatureAction_FireMissileWeapon(const CCreatureAction_FireMissileWeapon&) -- copy constructor: base copy, target pointer re-pointed, shot parameters copied, special-shot def pointer shared (reference count bumped)
// Leaf: ??0CCreatureAction_FireMissileWeapon@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6320, length 146 bytes, `ret 4`. Vtable 0x01285424.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0,
//          CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (CIntelligentPointer<const CThing> vtable 0x01237F1C).
// Shape: the DowseFire copy shape (0x0084C540) for PTarget, then the float/bool/long members copied through integer
//   registers in declaration order, and the CDefPointer's inline copy constructor: the def pointer is loaded into
//   edi, stored, null-tested and its reference count (+4) incremented in place.
// Layout: Ego_r.pdb puts PTarget at +0xb4 and the shot fields at +0xbc..+0xd0 (PDB CCreatureActionBase 0xb4 bytes,
//   retail 0xa8): +0xa8..+0xc4 here; engine/CCreatureAction_FireMissileWeapon.h is the PDB build and is not used.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_FireMissileWeapon.h"
CCreatureAction_FireMissileWeapon::CCreatureAction_FireMissileWeapon(const CCreatureAction_FireMissileWeapon& other)
    : CCreatureActionBase(other)
    , PTarget(other.PTarget)
    , ShotAccuracyPercentage(other.ShotAccuracyPercentage)
    , ShotDamageMultiplier(other.ShotDamageMultiplier)
    , ShotBuildupTime(other.ShotBuildupTime)
    , Decapitate(other.Decapitate)
    , DelayTimer(other.DelayTimer)
    , PSpecialShotDef(other.PSpecialShotDef)
{
}
