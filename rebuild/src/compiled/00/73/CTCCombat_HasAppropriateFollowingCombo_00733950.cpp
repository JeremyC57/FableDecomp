// CTCCombat::HasAppropriateFollowingCombo(const CAnimationEntry& entry) const: true when the combat animations of the parent creature hold one that can follow the combo stage of this entry.
// Leaf: ?HasAppropriateFollowingCombo@CTCCombat@@QBE_NABVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00733950, length 144 bytes (`ret 4`). Caller: 0x00734570. Name: all three PDBs.
// Callees: CAnimationEntry::GetComponent<CAnimComponentCombatComboChain> 0x00738980, CThingCreatureBase::GetCombatAnimationSet 0x00663260 (twice), std::for_each<..., CGetMaxComboStage>
//   0x00738F30, CAnimationSet::IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo> 0x00738F90.
// Layout: CTCCombat::ComboChainPos +0x0C, ComboChainID +0x10 (-999 = none), ParentCreature +0x24.
// Shape: Fable.exe keeps the component in a register while its out pointer lives in the argument slot; that needs the lookup in an inline function (GetComboChain, a name of this row:
//   none of the PDBs has one). The ends of Anims are read as in 0x00733910.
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
#define FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CTCCOMBAT_HASAPPROPRIATEFOLLOWINGCOMBO_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CGetMaxComboStage.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "engine/CAnimComponentCombatComboChain.h"
#include "stlport/fable_algorithm.h"

class CIsCombatAnimAppropriateFollowingCombo {                                     // the predicate of tc_combat.cpp (FableWin.pdb), 12 bytes
public:
    CIsCombatAnimAppropriateFollowingCombo(const CAnimComponentCombatComboChain& combo, long chain_pos, long max_stage)
        : CombatAnimCombo(combo), CurrentChainPos(chain_pos), MaxComboStage(max_stage) { }
private:
    const CAnimComponentCombatComboChain& CombatAnimCombo;                         // +0x00
    long CurrentChainPos;                                                          // +0x04
    long MaxComboStage;                                                            // +0x08
};

static inline const CAnimComponentCombatComboChain& GetComboChain(const CAnimationEntry& entry)
{
    const CAnimComponentCombatComboChain* combo;
    entry.GetComponent(&combo);
    return *combo;
}

bool CTCCombat::HasAppropriateFollowingCombo(const CAnimationEntry& entry) const
{
    const CAnimComponentCombatComboChain& combo = GetComboChain(entry);
    if (combo.ComboID != -999) {
        const CAnimationSet& set = ParentCreature->GetCombatAnimationSet();
        long max_stage;                                                            // GetComboMaxStage 0x00733910, expanded here by the compiler
        if (ComboChainID == -999)
            max_stage = 0;
        else {
            const CAnimationSet& chain_set = ParentCreature->GetCombatAnimationSet();
            max_stage = std::for_each(chain_set.First, chain_set.Last, CGetMaxComboStage(ComboChainID)).GetResult();
            if (max_stage == -777)
                max_stage = 0;
        }
        return set.IsAppropriateEntryExisting(CIsCombatAnimAppropriateFollowingCombo(combo, ComboChainPos, max_stage));
    }
    return false;
}
