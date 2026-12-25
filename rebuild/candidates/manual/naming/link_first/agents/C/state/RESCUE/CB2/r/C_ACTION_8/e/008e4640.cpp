// CCreatureAction_ScorpionTailPlunge::CCreatureAction_ScorpionTailPlunge(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING")), own vtable (0x01286494), then SetCombatAnimation("TAIL_PLUNGE")
// Label: the manifest row says CCreatureAction_BriarRoseShotFarInto (propagated); the stored vtable 0x01286494 is CCreatureAction_ScorpionTailPlunge (rtti-vtables.tsv).
// Leaf: ??0CCreatureAction_ScorpionTailPlunge@@QAE@AAVCThingCreatureBase@@0@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; owner and target are CThingCreatureBase references (were CThingCreatureBase* /
//   CThing*, forwarded only; R489-3). No engine header declares the class (NF533-1). The target reaches the
//   base ctor's CThing* parameter through a reinterpret_cast (CThingCreatureBase derives from CThing at offset 0; the types stay
//   forward-declared, as HEAD's model). Was
//   ??0CCreatureAction_ScorpionTailPlunge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4640, length 124 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (twice), GetSoundPair @ 0x008561A0 (`__fastcall`: ecx hidden
// result, edx owner; the name on the stack), CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&)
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionTailPlunge.h"
CCreatureAction_ScorpionTailPlunge::CCreatureAction_ScorpionTailPlunge(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING"))
{
    SetCombatAnimation("TAIL_PLUNGE");
}
