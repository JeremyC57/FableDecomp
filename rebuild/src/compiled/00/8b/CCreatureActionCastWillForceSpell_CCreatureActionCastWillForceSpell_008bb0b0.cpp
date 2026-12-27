// Leaf: ??0CCreatureAction_CastWillForceSpell@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase*, CThing*) -- will-spell combat action on a target (action code 150, silent sound pair): not immediate, not one-anim, level -1, animation "WILL_CAST_FORCE_SPELL_INTO"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BB0B0, length 119 bytes, `ret 8`. Vtable 0x0127B50C.
// Callees: CCombatActionBase::CCombatActionBase(owner, target, actionCode, const CSoundPair&) @ 0x00857F30,
//          CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0
//          (manifest label "CTCInGameMenu::SetPDef" is propagated), CCharString::~CCharString @ 0x0099EAE0.
// Shape: the CSoundPair temporary is zeroed by its inline constructor from ebx, which also serves the two bool
//   initialisers after the vtable store (ImmediateCast, OneAnimCast) -- the landed CastBattleCharge shape; LevelToCast
//   is the -1 immediate; the animation name is a scoped named CCharString whose constructor pushes are scheduled above
//   the vtable store.
// Layout: engine/CCreatureAction_CastWillForceSpell.h is the PDB build (members at +0x12c): the retail CCombatActionBase
//   is 0x114 bytes, so ImmediateCast/OneAnimCast/LevelToCast sit at +0x114/+0x115/+0x118 and the header is not used.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLFORCESPELL_CLASS
#define FABLE_RETAIL_VT_CCREATUREACTION_CASTWILLFORCESPELL
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLFORCESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillForceSpell.h"
CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
    , ImmediateCast(false)
    , OneAnimCast(false)
    , LevelToCast(-1)
{
    {
        CCharString name("WILL_CAST_FORCE_SPELL_INTO", -1);
        SetCombatAnimation(name);
    }
}
