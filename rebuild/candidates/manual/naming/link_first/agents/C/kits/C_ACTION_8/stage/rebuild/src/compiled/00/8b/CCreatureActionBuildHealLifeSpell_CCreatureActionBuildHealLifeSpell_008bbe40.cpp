// Leaf: ??0CCreatureAction_BuildHealLifeSpell@@QAE@AAVCThingCreatureBase@@_N@Z
// CCreatureAction_BuildHealLifeSpell::CCreatureAction_BuildHealLifeSpell(CThingCreatureBase*, bool) -- base CCombatActionBase(owner, 140, zeroed CSoundPair), own vtable (0x0127CBC4), then SetAnimationName("ST_BUILD_UP_HEAL_SELF" when healing self, else "ST_BUILD_UP_HEAL")
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBE40, length 110 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0,
// CCharString::~CCharString @ 0x0099EAE0.
// Shape: the sound pair is zeroed with immediates in the frame and passed by reference (arguments right to left: the pair,
// 0x8c, the owner); the flag byte is tested before the vtable store, the two literal addresses are selected into eax
// (`mov eax,A ; jne ; mov eax,B`) and ONE implicit CCharString temporary is built from the chosen pointer, re-addressed with
// `lea` for SetAnimationName and destroyed after it. `ret 8`.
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
#define FABLE_RETAIL_CCREATUREACTION_BUILDHEALLIFESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BUILDHEALLIFESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BuildHealLifeSpell.h"
CCreatureAction_BuildHealLifeSpell::CCreatureAction_BuildHealLifeSpell(CThingCreatureBase& owner, bool healSelf)
    : CCombatActionBase(owner, 140, CSoundPair())
{
    SetCombatAnimation(healSelf ? "ST_BUILD_UP_HEAL_SELF" : "ST_BUILD_UP_HEAL");
}
