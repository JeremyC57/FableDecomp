// CCreatureActionBase::Initialise() -- mark initialised; for an action with an animation entry that is not a combination anim, disable four creature-control flags (0x24, 0x25, 0x1f, 0x23) on the creature's interface-0x5A controller; update the action animation, optionally start at once, clear Finished
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00694D10, 181 bytes, virtual `?Initialise@CCreatureActionBase@@UAEXXZ`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingCreatureBase::IsAnimCombinationAnim 0x00662820,
//   CVectorMap::LowerBound 0x0040F020 (inlined GetInterface, type 0x5A = bit 26 of +0x28), the component's 0x0070B460
//   (returns the flag owner; manifest "CWorld::DrawGetEnvironment" is propagated), 0x0070D8C0 (thiscall, flag id; manifest
//   "CSpellContainerList::AddChild" is propagated), CCreatureActionBase::UpdateActionAnimation 0x00694890, virtual slots
//   57 (+0xe4) and 61 (+0xf4).
// Layout: engine/CCreatureActionBase.h offsets (PCreature +0x08, AddedActionAnim +0x60, Finished +0x61, Initialised +0x63,
//   PAnimEntry_Data +0x74); modelled locally because the header's vptr is a plain void* and this body makes virtual calls.
// Shape: the anim entry pointer is a named local read first (held in ebp); the creature is fetched into a named local
//   before the entry's dword is pushed; the entry's first dword is passed by value.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00694d10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Initialise@CCreatureActionBase@@UAEXXZ
// Flags: /O2 /Oy /W3
// FableWin 01DB52B0 and CCreatureActionBase slot 12.
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_SETASFINISHED
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_C3DANIMATIONINFO_LOADING
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"

void CCreatureActionBase::Initialise()
{
    CAnimationEntry* entry=PAnimEntry.Get();
    Initialised=true;
    if (entry) {
        CThingCreatureBase* creature=PCreature.Get();
        if (!creature->IsAnimCombinationAnim(entry->BankIndex)) {
            CTCAnimationComplex* controller;
            if (PCreature->GetTC(&controller)) {
                CAnimateThing& animation=controller->GetAnimation();
                animation.RemoveCombinationAnimsOfType(0x24);
                animation.RemoveCombinationAnimsOfType(0x25);
                animation.RemoveCombinationAnimsOfType(0x1f);
                animation.RemoveCombinationAnimsOfType(0x23);
            }
        }
    }
    UpdateActionAnimation();
    if (IsUsingAnimationMovement()) InitialiseActionMovement();
    Finished=false;
}
