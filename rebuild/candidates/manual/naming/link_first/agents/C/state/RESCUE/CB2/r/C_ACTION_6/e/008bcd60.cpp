// CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCreatureBase*, long, bool, long) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), LevelToCast (hoisted above the vtable store) and ImmediateCast from the arguments, own vtable
// Leaf: ??0CCreatureAction_CastWillFireballSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCD60, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x0127DF4C (rtti-vtables.tsv). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..); member names are the Ego_r.pdb names.
// `ret 10h`: four arguments; the fourth is never read (OneAnimCast stays untouched), so it is a placeholder here. No SetCombatAnimation call in this body.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLFIREBALLSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLFIREBALLSPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillFireballSpell.h"
CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCreatureBase& creature, long level_to_cast, bool immediate_cast, const CCharString& animation)
    : CCombatActionBase(creature, 150, CSoundPair())
    , ImmediateCast(immediate_cast)
    , LevelToCast(level_to_cast)
{
}
