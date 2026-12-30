// CTCCombat::SetBlockBroken(CThing& attacker) -- the creature's block was broken by the attacker: cancel the attacker's own block-counter timer, drop out of blocking, and reset the timers of every block-type combat ability
// Leaf: ?SetBlockBroken@CTCCombat@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00733F70, length 219 bytes, `ret 4`. Ego_d.pdb: tc_combat.cpp lines 1263-1279.
// Name: Ego_r.pdb / FableWin.pdb ?SetBlockBroken@CTCCombat@@QAEXAAVCThing@@@Z; the only caller is CCreatureAction_BlockBroken::Initialise (0x00855AD8), the twin of CTCCombat::SetBlocked 0x00734050.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (GetTC<CTCCombat>, TCI_COMBAT = 0x30), CTCCombat::UnsetBlocking 0x007338A0.
// Layout: engine/CTCCombat.h (BlockCounterTimer +0x50, CombatAbilities +0x70), engine/CCombatAbility.h (RepeatTimer, ActiveTimer).
// Shape: retail walks the tree for the upper bound first, then for the lower bound, both in place; CCombatAbility::Reset (home 0x007330E0) and
//   _Rb_global<bool>::_M_increment are expanded too. With equal_range(key) the call stays out of line (190 v 219 bytes).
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
#define FABLE_RETAIL_CTCCOMBAT_BLOCKING
#include "fable_string.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CThing.h"
#include "engine/CTCCombat.h"

void CTCCombat::SetBlockBroken(CThing& attacker)
{
    CTCCombat* attacker_combat;
    if (attacker.GetTC(&attacker_combat))
        attacker_combat->BlockCounterTimer = -1;
    UnsetBlocking();
    TCombatAbilityList::iterator last = CombatAbilities.upper_bound(COMBAT_ABILITY_DATA_BLOCK);
    for (TCombatAbilityList::iterator it = CombatAbilities.lower_bound(COMBAT_ABILITY_DATA_BLOCK); it != last; ++it)
        it->second.second.Reset();
}
