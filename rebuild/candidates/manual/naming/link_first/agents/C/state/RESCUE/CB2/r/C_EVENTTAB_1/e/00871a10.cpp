// NCreatureAction::CActionEventRemoveObject::Dispatch(CCreatureActionBase&) -- when the creature carries things: take the object out of the named hand slot and kill it
// Leaf: ?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00871A10, length 112 bytes, `ret 4` (the action argument is unused),
//   vtable 0x0125C1A0 slot 1.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 70 = bit 6 of the bitset dword at +0x28 =
//   CTCCarrying), CGameDefinitionManager::Get @ 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410,
//   CTCCarrying::RemoveThingInCarrySlot @ 0x006A16A0 (slot, bool), CThing::Kill(bool) @ 0x004C9B80.
// Name: FableWin.pdb `?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z`.
// Shape: the model is the landed sibling CActionEventAddObject::Dispatch @ 0x008718B0 (same out-parameter GetInterface
//   with the ternary entry pick; the lookup key lives in the `push ecx` slot); the Hand name is resolved to a
//   carry-slot index, a positive slot removes the carried thing (without dropping it) and a live thing (`!(flags91 & 1)`)
//   is killed immediately.
// Layout: Ego_r.pdb CActionEventBase {vptr, Finished +4, ActivationFrame +8, PThing +0xc, PCameraManager +0x10}, Hand +0x14.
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
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NCreatureActionEvents.h"

void NCreatureAction::CActionEventRemoveObject::Dispatch(CCreatureActionBase& action)
{
    CTCCarrying* carrying;
    if (GetThing().GetTC(&carrying)) {
        long slot = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(Hand);
        if (slot > 0) {
            CThing* thing = carrying->RemoveThingInCarrySlot(slot, false);
            if (thing != 0 && !thing->IsDead())
                thing->Kill(true);
        }
    }
}
