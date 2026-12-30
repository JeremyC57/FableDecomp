// CTCCombat::SetNextComboChainPos(const CCombatActionBase& action): advance the combo chain by the action's animation, or end it when that animation has no combo stage or nothing can follow.
// Leaf: ?SetNextComboChainPos@CTCCombat@@QAEXABVCCombatActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00734570, length 94 bytes (`ret 4`). Caller: 0x00857520. Name: all three PDBs.
// Callees: CAnimationEntry::GetComponent<CAnimComponentCombatComboChain> 0x00738980, HasAppropriateFollowingCombo 0x00733950.
// Layout: CTCCombat::ComboChainPos +0x0C (-777 = none), ComboChainID +0x10 (-999 = none); CCreatureActionBase::PAnimEntry +0x74.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CTCCOMBAT_SETNEXTCOMBOCHAINPOS_DECL
#define FABLE_RETAIL_CTCCOMBAT_HASAPPROPRIATEFOLLOWINGCOMBO_DECL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_COMBAT_NEXT_POS_PASS27
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "engine/CAnimComponentCombatComboChain.h"
#include "engine/CCombatActionBase.h"

void CTCCombat::SetNextComboChainPos(const CCombatActionBase& action)
{
    const CAnimationEntry* entry = action.GetPAnimationEntry().Get();
    const CAnimComponentCombatComboChain* combo;
    entry->GetComponent(&combo);
    if (combo->ComboStage != -777) {
        if (ComboChainPos == -777)
            ComboChainPos = 1;
        else
            ComboChainPos = ComboChainPos + 1;
        ComboChainID = combo->ComboID;
        if (HasAppropriateFollowingCombo(*entry))
            return;
    }
    ComboChainPos = -777;
    ComboChainID = -999;
}
