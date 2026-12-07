// CThingPlayerCreature::WorldUpdate() -- creature update plus the player extras: per-frame movement vector from the last position, look tracking, player control, animation, collision record reset and weapon trails
// Leaf: ?WorldUpdate@CThingPlayerCreature@@UAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AD9D0, length 284 bytes.
// Callees: CThingCreatureBase::UpdateAction @ 0x006643C0, CThingCreatureBase::WorldUpdate @ 0x006666A0 (called
// non-virtually, result dropped), the last-position getter @ 0x006A4D10 and CThing::PeekPos() const @ 0x006A4D00
// (this TU's out-of-line copies; catalog "CVertexBufferWin32::DoSizeof" is a propagated twin), CVectorMap::LowerBound
// @ 0x0040F020 (interfaces 0x43 = CTCLook, bit 3 of +0x28, and 0x4c = CTCWeaponTrail, bit 12 of +0x28),
// CTCLook::TrackNearestInterestingThing(bool) @ 0x00753840, CThingPlayerCreature::UpdatePlayerControl @ 0x006AD970,
// CThingCreatureBase::UpdateAnimation(float) @ 0x00665860, CTCWeaponTrail::UpdateWeaponTrails @ 0x0076EFA0.
// Layout (retail): CThing interface bitset +0x20, map +0x44; CThingCreatureBase MovementVector +0x10c, the update flags
// byte +0x15d (bit 1: a last position exists); CThingPlayerCreature CollidedWithThing +0x1cc, LastThingCollisionNormal
// +0x1cd, LastThingCollisionPosition +0x1d9 (Ego_r.pdb - 0x2c; the two vectors are byte-packed in the PDB as well).
// Shape: `MovementVector = PeekPos() - PeekLastPos()` through a frame temporary copied dword by dword (the right
// operand's getter runs first); the animation step is a literal 0.0f pushed from the zero register; the collision
// vectors are cleared with chained `X = Y = Z = 0.0f` (Z first; a C3DVector temporary goes through the frame), which
// is what makes VC7.1 keep 0 (and the flag mask 2) in ebx; the look component comes through the out-parameter
// GetInterface (component in eax, moved to ecx after the push), the weapon trail through the plain entry pick.
// Agent BEH34 (2026-12-07): full port onto the shared headers (the uUA debt: BEH32's R522-7 in-place access rename kept the row-local
//   models; the 0x00834760 CThingAICreature::WorldUpdate port's form): CThingPlayerCreature.h `_WORLDUPDATE` (new add-only opt-in: the
//   WorldUpdate override and the public UpdatePlayerControl), CThingCreatureBase.h `_WORLDUPDATE` / `_UPDATEANIMATION` / `_UPDATEACTION`,
//   CThingPhysical.h `_PEEKLASTPOS`, CThing.h GetTC expanded, CTCLook.h (TrackNearestInterestingThing), CTCWeaponTrail.h
//   `_UPDATEWEAPONTRAILS`; the +0x15D bit 1 is CThingCreatureBase::UpdateMovementVectorThisFrame (Ego_r bitfield).
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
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

bool CThingPlayerCreature::WorldUpdate()
{
    UpdateAction();
    CThingCreatureBase::WorldUpdate();
    if (UpdateMovementVectorThisFrame)
        MovementVector = PeekPos() - PeekLastPos();
    UpdateMovementVectorThisFrame = true;
    CTCLook* look;
    if (GetTC(TCI_LOOK, &look))
        look->TrackNearestInterestingThing(true);
    UpdatePlayerControl();
    UpdateAnimation(0.0f);
    CollidedWithThing = false;
    LastThingCollisionNormal.X = LastThingCollisionNormal.Y = LastThingCollisionNormal.Z = 0.0f;
    LastThingCollisionPosition.X = LastThingCollisionPosition.Y = LastThingCollisionPosition.Z = 0.0f;
    CTCWeaponTrail* weapon_trail;
    if (GetTC(TCI_WEAPON_TRAIL, &weapon_trail))
        weapon_trail->UpdateWeaponTrails();
    return false;
}
