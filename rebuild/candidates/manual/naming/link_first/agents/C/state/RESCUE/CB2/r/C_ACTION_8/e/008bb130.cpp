// CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase*, CThing*, long, bool, const CCharString&) -- targeted form: base CCombatActionBase(owner, target, 150, zeroed sound), ImmediateCast / LevelToCast from the arguments; a non-empty animation name is a one-anim cast with it, else "WILL_CAST_FORCE_SPELL_INTO"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BB130, length 197 bytes (+ int3 padding), `ret 14h`. Vtable 0x0127B50C.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) 0x00857F30,
// CBasicString<char>::operator==(const char*) 0x004115A0 (the inline CCharString compare on a non-null block; a null block is
// the strcmp intrinsic against the pooled "" @ 0x0122D70E, `repe cmpsb`), SetAnimationName 0x008574D0, CCharString ctor
// 0x0099EBF0 / dtor 0x0099EAE0.
// Shape: init-list members in declaration order (ImmediateCast, LevelToCast); the custom-name branch falls through with its own
// epilogue, the default branch builds the scoped named literal string.
// Layout: as the landed sibling constructor 0x008BB0B0 (PDB header + 0x18 = retail offsets).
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
CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase& owner, CThingCreatureBase& target, long levelToCast, bool immediateCast,
                                                                       const CCharString& animationName)
    : CCombatActionBase(owner, target, 150, CSoundPair())
    , ImmediateCast(immediateCast)
    , LevelToCast(levelToCast)
{
    if (animationName.PStringData == 0) {
        if (strcmp("", "") == 0)
            goto empty;
    } else if (animationName.PStringData->Data == "")
        goto empty;
    OneAnimCast = true;
    SetCombatAnimation(animationName);
    return;
empty:
    OneAnimCast = false;
    SetCombatAnimation("WILL_CAST_FORCE_SPELL_INTO");
}
