// Leaf: ??0CCreatureAction_PlayCombatAnimationWithLooking@@QAE@AAVCThingCreatureBase@@ABVCCharString@@_N@Z
// CCreatureAction_PlayCombatAnimationWithLooking::CCreatureAction_PlayCombatAnimationWithLooking(CThingCreatureBase& creature, const CCharString& animation, bool flag) -- forward the three arguments to the CCreatureAction_PlayCombatAnimation constructor, then store this class's vtable
// Retail: Fable.exe (TLC, VC7.1) @ 0x008b80e0, 37 bytes, thiscall, `ret 0Ch`.
// Identity (proven): it stores vtable 0x0127A74C (RTTI .?AVCCreatureAction_PlayCombatAnimationWithLooking@@, base CCreatureAction_PlayCombatAnimation) after the base constructor 0x008B7FF0 (bound ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@_N@Z); Ego_r.pdb ??0CCreatureAction_PlayCombatAnimationWithLooking@@QAE@AAVCThingCreatureBase@@ABVCCharString@@_N@Z; caller CActionPlayCombatAnimation::Update 0x00712A80.
// Callees: the base constructor 0x008B7FF0; vtable 0x0127A74C.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING_RTTI_DECLS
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
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PlayCombatAnimationWithLooking.h"
CCreatureAction_PlayCombatAnimationWithLooking::CCreatureAction_PlayCombatAnimationWithLooking(CThingCreatureBase& creature, const CCharString& animation, bool flag)
    : CCreatureAction_PlayCombatAnimation(creature, animation, flag)
{
}
