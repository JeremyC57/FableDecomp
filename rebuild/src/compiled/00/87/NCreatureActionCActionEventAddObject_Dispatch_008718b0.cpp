// NCreatureAction::CActionEventAddObject::Dispatch(CCreatureActionBase&) -- when the creature can carry: resolve the hand slot and the object def by name, create the object at the creature's position for the main player and put it in that carry slot, optionally tagging it to be destroyed when the action finishes
// Leaf: ?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retry 10b (combined accessor sweeps, FIXES B-4/B-15): the player manager and the script thing are read through inline getters (`CMainGameComponent::Get()->GetPlayerManager()`, `GetThing()`); plain member reads give the parked register difference.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008718B0, length 339 bytes (`ret 4`; the action argument is unused).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 70 = bit 6 of the bitset dword at +0x28 =
//          CTCCarrying), CPlayerManager::GetMainPlayerNumber @ 0x00449700 (manifest "CWorld::DrawGetEnvironment" is
//          propagated; CMainGameComponent::Get() @ 0x013B86A0 +0x1c), CThing::GetPos @ 0x004C73D0, CGameDefinitionManager::Get
//          @ 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410 (x2), CCharString(const char*, long)
//          @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0 ("" @ 0x0122D70E, "CTCDestroyThingOnActionFinish" @ 0x0123E144), the
//          thing-object creator @ 0x00703210 (__fastcall: def in ecx, position in edx; player, orientation, flags, name on the
//          stack), CTCCarrying::PutThingInCarrySlot @ 0x006A1F80, CThing::AddTC @ 0x004C9D60.
// Shape: everything sits under the carrying-component hit (the out pointer is spilled and reloaded for the carry call);
//          the position is copied through the C3DVector user copy constructor and the orientation is the default
//          CRightHandedSet (0,0,1 / 0,1,0) stored after the position; the hand-slot index is tested first, and the rest of
//          the body is a __forceinline helper so VC7.1 pushes ebp inside that branch; both strings are implicit conversions
//          (built before the pushes, `lea`-addressed); the created thing's alive test is `p && !(p->flags & 1)`.
// Layout: Ego_r.pdb CActionEventAddObject (32 bytes): CActionEventBase {vptr, Finished +4, ActivationFrame +8, PThing +0xc,
//          PCameraManager +0x10}, Object +0x14, Hand +0x18, DestroyOnExit +0x1c.
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_PUTTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CThingObject.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/ThingAlive.h"

void NCreatureAction::CActionEventAddObject::Dispatch(CCreatureActionBase& action)
{
    CTCCarrying* carrying;
    if (!GetThing().GetTC(&carrying))
        return;
    long player = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayerNumber();
    C3DVector position = GetThing().GetPos();
    CRightHandedSet orientation(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f));
    long slot = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(Hand);
    if (slot > 0) {
        long objectDef = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(Object);
        if (objectDef > 0) {
            CThingObject* thing = CThingObject::Create(objectDef, position, player, &orientation, 0, "");
            if (IS_THING_ALIVE(thing)) {
                carrying->PutThingInCarrySlot(*thing, slot, true);
                if (DestroyOnExit)
                    thing->AddTC("CTCDestroyThingOnActionFinish", false, 0);
            }
        }
    }
}
