// CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(long, CThingCreatureBase*, const CCharString&) -- the level at +0x114, base CCombatActionBase(owner, 145, zeroed CSoundPair), own vtable (0x012840F4), then the animation name is set
// Leaf: ??0CCreatureAction_ReleaseTimeSpell@@QAE@PAXAAVCThingCreatureBase@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CDFF0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0.
// Shape: `ret 0Ch`; the first argument is the level (stored after the vtable), the owner is the second, the name the third.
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
#define FABLE_RETAIL_CCREATUREACTION_RELEASETIMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_RELEASETIMESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ReleaseTimeSpell.h"
CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(void* haste_key, CThingCreatureBase& creature, const CCharString& animation)
    : CCombatActionBase(creature, 145, CSoundPair())
    , HasteKey(haste_key)
{
    SetCombatAnimation(animation);
}
