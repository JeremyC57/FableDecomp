// CCreatureAction_FinishWillForceSpell::CCreatureAction_FinishWillForceSpell(CThingCreatureBase*, long) -- combat action 145 with the creature's FORCE_PUSH sound pair; the deliver animation follows the spell level (0..3)
// Leaf: ??0CCreatureAction_FinishWillForceSpell@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BB320, 284 bytes + its 16-byte jump table (0x008BB43C, inside the catalog row),
//   `ret 8`; vtable 0x0127B87C.
// Callees: CCharString(const char*, long) 0x0099EBF0 ("FORCE_PUSH" 0x01268358, "WILL_CAST_FORCE_SPELL_DELIVER_LEVEL_1..4"
//   0x0127B850 / 0x0127B828 / 0x0127B800 / 0x0127B7D8), the creature's virtual slot 89 (+0x164: the combat sound pair for a
//   name, CSoundPair by value through the hidden pointer), CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&)
//   0x00858030, ~CCharString 0x0099EAE0, CCombatActionBase::SetCombatAnimation 0x008574D0.
// Shape: the sound pair is a by-value temporary in the base initializer (its name string an implicit conversion built
//   before the argument pushes); the vtable store is scheduled into the switch range test; a dense four-case switch
//   (jump table, `ja` to the shared epilogue) whose arms are implicit-conversion SetAnimationName calls -- each arm's
//   string temporary gets its own frame word (the dead argument slots and the two frame words), and VC duplicates the
//   epilogue into every arm.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_FINISHWILLFORCESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_FINISHWILLFORCESPELL_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_FinishWillForceSpell.h"
CCreatureAction_FinishWillForceSpell::CCreatureAction_FinishWillForceSpell(CThingCreatureBase& owner, long level)
    : CCombatActionBase(owner, 145, owner.GetSoundPair("FORCE_PUSH"))
{
    switch (level) {
    case 0:
        SetCombatAnimation("WILL_CAST_FORCE_SPELL_DELIVER_LEVEL_1");
        break;
    case 1:
        SetCombatAnimation("WILL_CAST_FORCE_SPELL_DELIVER_LEVEL_2");
        break;
    case 2:
        SetCombatAnimation("WILL_CAST_FORCE_SPELL_DELIVER_LEVEL_3");
        break;
    case 3:
        SetCombatAnimation("WILL_CAST_FORCE_SPELL_DELIVER_LEVEL_4");
        break;
    }
}
