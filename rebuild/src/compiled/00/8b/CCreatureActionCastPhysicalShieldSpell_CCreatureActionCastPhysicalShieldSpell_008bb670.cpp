// CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x0127BDCC), ImmediateCast / OneAnimCast cleared, LevelToCast -1, TimeLimit 0, then SetAnimationName("ST_RELEASE_PHYSICAL_SHIELD")
// Leaf: ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BB670, length 120 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0,
// CCharString::~CCharString @ 0x0099EAE0.
// Shape: one zero register (ebx) zeroes the sound pair in the frame and later the two flag bytes and TimeLimit; base
// arguments right to left (the pair, 0x96, the owner); the init-list stores (declaration order, the -1 as an immediate) sink
// below the vtable store and between the animation name's pushes and its constructor call; the name is an implicit
// CCharString temporary re-addressed with `lea` for SetAnimationName and destroyed after it. `ret 4`.
// Layout: retail CCombatActionBase is 0x114 bytes (the PDB build is larger), so the members are at +0x114 / +0x115 / +0x118 / +0x11c (ShieldHealth +0x120 untouched).
// Naming (NF457, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELD_OVERRIDES
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELDSPELL_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELDSPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastPhysicalShieldSpell.h"
CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
    , ImmediateCast(false)
    , OneAnimCast(false)
    , LevelToCast(-1)
    , TimeLimit(0)
{
    {
        CCharString name("ST_RELEASE_PHYSICAL_SHIELD", -1);
        SetCombatAnimation(name);
    }
}
