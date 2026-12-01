// NCameraModes::CBase::GetObservedThingCurrentMeshHeight() const -- the observed creature's current mesh height, or 1.0 when the observed
//   thing is dead / missing or not a creature
// Leaf: ?GetObservedThingCurrentMeshHeight@CBase@NCameraModes@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084D8B0, 81 bytes, `ret` (vtable slot 15 of NCameraModes::CBase 0x0124DD74 and the 17
//   derived camera modes that inherit it).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3, the inline GetObservedThing: CameraManager +0x40, PObservedThing +0x100),
//   CThingCreatureBase::GetCurrentMeshHeight @ 0x00661AA0.
// NF559 (2026-11-30, NF556-4 reopened R499-2 row; NF557-1 / NF556-1): onto engine/NCameraModes_CBase.h (FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
//   declares the public virtual const member, line 33) with engine/CGameCameraManager.h (PObservedThing +0x100) and the inline
//   GetObservedThing of the landed sibling 0x0084D910; Ego_r.pdb / FableWin.pdb ?GetObservedThingCurrentMeshHeight@CBase@NCameraModes@@UBEMXZ
//   (also tabled here from 0x0087BA90). Callee: the row now binds Ego_r.pdb / FableWin.pdb ?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ
//   to 0x00661AA0 (was the stand-in ?GetCurrentMeshHeight@CThing@@QAEMXZ). Second check (NF542-2): the Ego_r twin 0x00845420 calls GetPItem
//   three times and ends in a tail jump to ?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ; FableWin's 0x02885D40 calls GetObservedThing,
//   IS_THING_ALIVE<const CThingGameObject*>, GetObservedThing, GetTypeFlags, GetObservedThing, the CThingCreatureBase dynamic cast,
//   GetCurrentMeshHeight. Was the row-local ?GetObservedThingCurrentMeshHeight@CBase@@QAEMXZ.
// Shape: the height is a named local so the call is not a tail jump (retail `call ; pop esi ; ret`); the fallback is the float 1.0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_MESHSIZE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCURRENTMESHHEIGHT   // HP33: the dedicated opt-in (was the borrowed FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_CGAMECAMERAMANAGER_GETOBSERVEDTHING
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/CGameCameraManager.h"

namespace NCameraModes {
inline const CThingGameObject* CBase::GetObservedThing() const
{
    return CameraManager.GetObservedThing();
}

float CBase::GetObservedThingCurrentMeshHeight() const
{
    if (IS_THING_ALIVE(GetObservedThing()) && (GetObservedThing()->GetTypeFlags() & 8)) {
        float height = static_cast<const CThingCreatureBase*>(GetObservedThing())->GetCurrentMeshHeight();
        return height;
    }
    return 1.0f;
}
}
