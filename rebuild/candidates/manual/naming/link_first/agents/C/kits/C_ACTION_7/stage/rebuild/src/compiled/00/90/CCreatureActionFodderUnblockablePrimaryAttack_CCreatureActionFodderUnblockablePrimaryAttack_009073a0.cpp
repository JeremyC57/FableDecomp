// CCreatureAction_FodderUnblockablePrimaryAttack::CCreatureAction_FodderUnblockablePrimaryAttack(CThingCreatureBase&, CThing&) -- combat action on a target: base CCombatActionBase(owner, target, 150, GetSoundPair(owner, null name)), then its own vtable
// Leaf: ??0CCreatureAction_FodderUnblockablePrimaryAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009073A0, 84 bytes (96 with int3 padding), thiscall `ret 8`.
// Identity (proven): CCreatureAction_FodderUnblockablePrimaryAttack::CCreatureAction_FodderUnblockablePrimaryAttack; evidence: the body stores vtable 0x0128DD04, whose RTTI is .?AVCCreatureAction_FodderUnblockablePrimaryAttack@@; the
//   two-reference constructor ??0CCreatureAction_FodderUnblockablePrimaryAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z is in FableWin.pdb (the class's other constructor is the copy constructor).
// Label: the manifest's "CCreatureAction_DragonRoar" is propagated across family H030 (seven combat-action constructors that differ only
//   in the vtable).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, GetSoundPair (__fastcall) 0x008561A0,
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30 (FableWin.pdb
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z), CCharString::~CCharString 0x0099EAE0.
// Shape: the landed CCreatureAction_MidAttack360 0x0090A700 model with the sound name a null pointer converted implicitly
//   (`push -1 ; push 0`, as the landed CCreatureAction_NymphSummonOutOf 0x008CA600); the 8-byte CSoundPair comes back through
//   the hidden pointer, the string temporary dies after the base constructor, then the vtable store.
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
#define FABLE_RETAIL_CCREATUREACTION_FODDERUNBLOCKABLEPRIMARYATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_FODDERUNBLOCKABLEPRIMARYATTACK_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_FodderUnblockablePrimaryAttack.h"
CCreatureAction_FodderUnblockablePrimaryAttack::CCreatureAction_FodderUnblockablePrimaryAttack(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, static_cast<const char*>(0)))
{
}
