// CCreatureAction_ScorpionTailWithdraw::CCreatureAction_ScorpionTailWithdraw(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING")), own vtable (0x01286334), then SetCombatAnimation("TAIL_PLUNGE_WITHDRAW")
// Label: the manifest row says CCreatureAction_BriarRoseShotFarInto (propagated); the stored vtable 0x01286334 is CCreatureAction_ScorpionTailWithdraw (rtti-vtables.tsv).
// Leaf: ??0CCreatureAction_ScorpionTailWithdraw@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E45B0, length 124 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (twice), GetSoundPair @ 0x008561A0 (`__fastcall`: ecx hidden
// result, edx owner; the name on the stack), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&)
// @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0 (twice), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0.
// Shape: both names are IMPLICIT conversion temporaries (`push -1 ; push offset`, re-addressed with `lea` for the use): the
// sound name is built before the owner load and dies after the base constructor; the vtable store is scheduled between the
// second temporary's pushes and its constructor call, the animation name dies after SetCombatAnimation. `ret 8`.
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
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONTAILWITHDRAW_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONTAILWITHDRAW_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionTailWithdraw.h"
CCreatureAction_ScorpionTailWithdraw::CCreatureAction_ScorpionTailWithdraw(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING"))
{
    SetCombatAnimation("TAIL_PLUNGE_WITHDRAW");
}
