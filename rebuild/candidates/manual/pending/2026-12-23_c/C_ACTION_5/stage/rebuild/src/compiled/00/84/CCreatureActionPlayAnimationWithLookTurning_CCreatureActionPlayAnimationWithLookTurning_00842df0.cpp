// CCreatureAction_PlayAnimationWithLookTurning::CCreatureAction_PlayAnimationWithLookTurning(CThingCreatureBase&, const CAnimationEntry&, bool, bool, long, const CSoundPair&, bool, bool, bool, long, long) -- forwards every play setting to the full play-animation base, then the look-turning vtable
// Leaf: ??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@_N2JABVCSoundPair@@222JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00842DF0, 77 bytes, `ret 2Ch`, returns this.
// Identity: ??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@_N2JABVCSoundPair@@222JJ@Z (Ego_r.pdb); the own vtable stored after the base constructor is 0x012740F4 =
//   CCreatureAction_PlayAnimationWithLookTurning (RTTI). The manifest label "CCreatureAction_PlayAnimationWithLookTurning_Construct" is descriptive.
// Callee: CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation 0x008425E0 (landed; the full overload).
// Layout: the class adds no data to its 0xB4-byte base (the landed Clone 0x0084C4E0 model).
// Shape: an init-list base call with the arguments passed straight through (re-read from the stack right to left), then
//   the derived vtable store; the PDB reference parameters.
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
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayAnimationWithLookTurning.h"
CCreatureAction_PlayAnimationWithLookTurning::CCreatureAction_PlayAnimationWithLookTurning(CThingCreatureBase& creature, const CAnimationEntry& anim, bool stayOnLastFrame, bool looping, long numberOfTimesToLoop, const CSoundPair& sound,
        bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d)
    : CCreatureAction_PlayAnimation(creature, anim, stayOnLastFrame, looping, numberOfTimesToLoop, sound, useAnimationMovement, usePhysics, cameraUpdate, c, d)
{
}
