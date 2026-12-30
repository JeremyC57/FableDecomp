// CTCCombat::OnKnockDown() -- the creature was knocked down: reset the timers of every block-type combat ability, switch the creature's body reorienter on, and cancel any mutex special ability it is using
// Leaf: ?OnKnockDown@CTCCombat@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007340B0, length 221 bytes, `ret`. Ego_d.pdb: tc_combat.cpp lines 1551-1566.
// Name: Ego_r.pdb / FableWin.pdb ?OnKnockDown@CTCCombat@@QAEXXZ; the only caller is NCreatureMode::CModeKnockedDown::OnActivate (0x008D9504).
// Callees: CThingCreatureBase::SetBodyReorienterActive(bool) 0x00663490, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (GetTC<CTCSpecialAbilities>,
//   TCI_SPECIAL_ABILITIES = 0xA7), CTCSpecialAbilities::CancelCurrentMutexAbility 0x0072B420.
// Layout: engine/CTCCombat.h (ParentCreature +0x24, CombatAbilities +0x70), engine/CCombatAbility.h (RepeatTimer, ActiveTimer).
// Shape: the walk over the block abilities is that of SetBlockBroken 0x00733F70 (upper bound first, all in place).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITY_MEMBERS
#define FABLE_RETAIL_CCOMBATABILITY_RESET_BODY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // no erase(key) call in this row: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_MUTABLE_ITERATOR_OWNER_PASS30
#define FABLE_RETAIL_CTCCOMBAT_SETBLOCKBROKEN_ONKNOCKDOWN_DECL
#define FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_CTCSPECIALABILITIES_CANCELCURRENTMUTEXABILITY
#include "fable_string.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCCombat.h"

void CTCCombat::OnKnockDown()
{
    TCombatAbilityList::iterator last = CombatAbilities.upper_bound(COMBAT_ABILITY_DATA_BLOCK);
    for (TCombatAbilityList::iterator it = CombatAbilities.lower_bound(COMBAT_ABILITY_DATA_BLOCK); it != last; ++it)
        it->second.second.Reset();
    ParentCreature->SetBodyReorienterActive(true);
    CTCSpecialAbilities* abilities;
    if (ParentCreature->GetTC(&abilities))
        abilities->CancelCurrentMutexAbility();
}
