// CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCreatureBase&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), ImmediateCast/OneAnimCast cleared, own vtable (0x0127DF4C), LevelToCast = -1
// Leaf: ??0CCreatureAction_CastWillFireballSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCD10, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030
// Shape: the two byte stores (+0x114, +0x115, from the zeroed ebx that also built the sound pair) come BEFORE this
// class's vtable store and the -1 store after it: the bytes belong to an inlined `__declspec(novtable)` intermediate
// base (a spell-cast base that stores no vtable of its own, GOTCHAS wave 23), the long is this class's own init-list
// member. Names from engine/CCreatureAction_CastWillFireballSpell.h (PDB +0x12c/+0x12d/+0x130; retail
// CCombatActionBase is 0x114 bytes, so +0x114/+0x115/+0x118 here).
// Naming (NF459, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_CastWillFireballSpell@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_CastWillFireballSpell@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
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
CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
    , ImmediateCast(false)
    , OneAnimCast(false)
    , LevelToCast(-1)
{
}
