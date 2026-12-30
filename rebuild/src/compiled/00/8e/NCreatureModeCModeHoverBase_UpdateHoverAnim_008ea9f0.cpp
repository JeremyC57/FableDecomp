// NCreatureMode::CModeHoverBase::UpdateHoverAnim() -- if a hover animation is queued, start it as the main animation (mode 6
//   when both it and the current animation loop, else 2) and pop it; otherwise pick the best hover state for the creature's
//   movement vector and facing and, when the state's animation differs from the current looping one or the current animation is empty or
//   finished, queue it (unless it resolves to the DEFAULT entry) and make it current
// Leaf: ?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ
// DEF67 hover8 (2026-12-09): the row-local CCharString, CAnimInit, CAnimateThing, CTCAnimationComplex, CAnimationEntry, CTCDriverBase, CThingCreatureBase,
//   CCountedPointer (with its hand-written const specialisation), CModeBase, CModeHoverBase and CAnimQueue models replaced by the shared engine headers and
//   stlport/fable_containers.h's list (engine/CAnimSet.h add-only opt-in FABLE_RETAIL_CANIMSET_ISLOOPING). Same bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EA9F0, 570 bytes (`ret`).
// Identity: Ego_r.pdb / FableWin.pdb ?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ (private, non-virtual; called by AnimUpdate 0x008EAC30).
// Callees: CVectorMap::LowerBound 0x0040F020 (inline GetTC TCI_ANIMATION), CTCAnimationComplex::GetAnimation 0x0070B460, virtual slot 13
//   GetAnimUpdateType (+0x34), CAnimInit::Init 0x0070C050, CAnimateThing::SetMainAnim 0x0070D580, list erase 0x008EBF30 / push_back 0x008EBF90,
//   operator delete 0x00BFE9BC, CThing::PhysicsTC (+0x60) virtual slot 70 CTCPhysicsBase::GetFacingVector (+0x118, a C3DVector by value),
//   GetBestHoverState 0x008EA930, CCharString copy 0x0099EC30 / (const char*, long) 0x0099EBF0 / != 0x0099E900 / = 0x0099EFB0 / dtor 0x0099EAE0,
//   CThingCreatureBase::GetRandomAnimFromName 0x00662D80, operator new 0x00BFEA1A, CCountedPointer<CHoverAnim>(T*) 0x008EBE90 / dtor 0x0073D630.
// Data: "DEFAULT" 0x01230554.
// Shape: the queued anim is a CCountedPointer<const CHoverAnim> copy (the header's converting constructor; its release is expanded, while the
//   non-const temporary's destructor is called); the main-anim Looping / Finished tests are FableWin's inline CAnimSet::IsLooping / IsFinished
//   through CAnimateThing::PeekMainAnim; the CAnimInit is a temporary in the SetMainAnim call; if/else (not an early return).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
namespace NCreatureMode { class CModeStrafe; }
#define FABLE_RETAIL_CANIMSET_ISLOOPING
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKMOVEMENTVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

namespace NCreatureMode {
void CModeHoverBase::UpdateHoverAnim()
{
    CThingCreatureBase& creature = (CThingCreatureBase&)ParentThing;
    CTCAnimationComplex* animComplex;
    ParentThing.GetTC(TCI_ANIMATION, &animComplex);
    CAnimateThing& animation = animComplex->GetAnimation();
    if (!AnimQueue.empty()) {
        CCountedPointer<const CHoverAnim> hoverAnim = AnimQueue.front();
        long mode;
        if (hoverAnim->Looping && animation.PeekMainAnim().IsLooping())
            mode = 6;
        else
            mode = 2;
        animation.SetMainAnim(CAnimInit(5, 0, hoverAnim->AnimToUse->BankIndex, GetAnimUpdateType(), hoverAnim->Looping, 0, 100), mode, 0);
        AnimQueue.pop_front();
    } else {
        C3DVector movement = creature.PeekMovementVector();
        C3DVector facing = creature.GetPhysicsTC()->GetFacingVector();
        const CHoverState* state = GetBestHoverState(movement, facing);
        if (state)
            PCurrentState = (CHoverState*)state;
        CCharString name(PCurrentState->AnimName);
        if ((CurrentName != name && animation.PeekMainAnim().IsLooping()) || animation.IsMainAnimFinished()) {
            const CAnimationEntry& defaultEntry = creature.GetRandomAnimFromName("DEFAULT", -1);
            const CAnimationEntry& entry = creature.GetRandomAnimFromName(name, -1);
            if (&entry != &defaultEntry)
                AnimQueue.push_back(CCountedPointer<CHoverAnim>(new CHoverAnim(entry, name, true)));
            CurrentName = name;
        }
    }
}
}
