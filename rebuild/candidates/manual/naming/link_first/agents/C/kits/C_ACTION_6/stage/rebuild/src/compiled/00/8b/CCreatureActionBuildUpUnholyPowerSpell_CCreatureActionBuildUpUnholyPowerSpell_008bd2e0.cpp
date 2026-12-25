// CCreatureAction_BuildUpUnholyPowerSpell::CCreatureAction_BuildUpUnholyPowerSpell(CThingCreatureBase&, CCharString) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x0127EE44), then the by-value animation name is applied
// Leaf: ??0CCreatureAction_BuildUpUnholyPowerSpell@@QAE@AAVCThingCreatureBase@@VCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BD2E0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0
// Shape: the second argument is a CCharString passed BY VALUE (one dword in the argument area: retail passes its
// address, `lea edx,[esp+14h]`, to the setter and destroys it in place before returning -- __fastcall callee-destroyed
// by-value parameter, hence `ret 8` with a destructor call on the argument slot). No local string is built.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
// 0x008BD390, the constructor of the derived class, stands in this file too (its row is a thin row of it): Ego_r.pdb and FableWin.pdb have both in creature_action_will.obj,
// and Fable.exe has this constructor expanded in place there.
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
#define FABLE_RETAIL_CCREATUREACTION_UNHOLYPOWER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BuildUpUnholyPowerSpell.h"
#include "engine/CCreatureAction_ReleaseAndLoopUnholyPowerSpell.h"
CCreatureAction_BuildUpUnholyPowerSpell::CCreatureAction_BuildUpUnholyPowerSpell(CThingCreatureBase& creature, CCharString animation)
    : CCombatActionBase(creature, 150, CSoundPair())
{
    SetCombatAnimation(animation);
}

CCreatureAction_ReleaseAndLoopUnholyPowerSpell::CCreatureAction_ReleaseAndLoopUnholyPowerSpell(CThingCreatureBase& creature)
    : CCreatureAction_BuildUpUnholyPowerSpell(creature, CCharString("ST_RELEASE_LOOP_UNHOLY_POWER", -1))
{
}
