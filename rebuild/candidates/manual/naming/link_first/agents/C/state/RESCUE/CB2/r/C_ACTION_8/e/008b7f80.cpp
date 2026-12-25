// CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase&, CThingCreatureBase&, const CCharString&, bool) -- base
//   CCombatActionBase(owner, target, 50, CSoundPair()), three flag bytes, then the animation name
// Leaf: ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z
// Agent BEH6 (2026-12-06, run pca; NAME_FIXES_QUEUE land1123nf297): the self is the Ego_r.pdb (0x008F0D10) + FableWin.pdb spelling
//   ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z (both creatures by reference: the second argument is a
//   CThingCreatureBase&, the `0` back-reference); was the pointer stand-in ...@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N@Z. The base
//   call now passes the target as the CThing& of the base constructor's PDB spelling ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@J
//   ABVCSoundPair@@@Z (Ego_r 0x00838C40 + FableWin; retail 0x00857F30, the table line witnessed by 0x00906380; engine/CCombatActionBase.h declares the
//   same constructor), a derived-to-base conversion the real hierarchy gives: engine/CThing.h + engine/CThingCreatureBase.h (the retail branches of the
//   landed 0x00986060 preamble) replace the two forward declarations, engine/CSoundPair.h and fable_string.h the local CSoundPair / CCharString models.
//   The action classes stay row-local, as at HEAD (a port onto engine/CCreatureAction_PlayCombatAnimation.h's retail branch was not probed: debt).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B7F80, length 97 bytes (+ int3 padding). Vtable 0x0127A604.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30,
// CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0.
// Shape: the zeroed sound pair's two words are written with immediates after the pushes (no free zero register here); the three
// bytes at +0x114..+0x116 are initialiser-list members stored after the vtable; the name reference is pushed before them.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner, CThingCreatureBase& target, const CCharString& animationName, bool flag)
    : CCombatActionBase(owner, target, 50, CSoundPair())
    , FaceTarget(flag)
    , UsePhysics(true)
    , AlwaysUseMovementInAnim(false)
{
    SetCombatAnimation(animationName);
}
