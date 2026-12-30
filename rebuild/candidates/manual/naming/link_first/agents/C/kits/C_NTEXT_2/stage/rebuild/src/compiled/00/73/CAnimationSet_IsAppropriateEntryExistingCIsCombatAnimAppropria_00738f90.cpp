// CAnimationSet::IsAppropriateEntryExisting(const CIsCombatAnimAppropriateFollowingCombo& predicate) const -- whether an animation of the set can follow the combo
// Leaf: ??$IsAppropriateEntryExisting@VCIsCombatAnimAppropriateFollowingCombo@@@CAnimationSet@@QBE_NABVCIsCombatAnimAppropriateFollowingCombo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738F90, 99 bytes, `ret 4`. Callee: CAnimationEntry::GetComponent<CAnimComponentCombatComboChain> 0x00738980.
// Shape: the predicate is expanded; the end of the vector is taken before the loop.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_ISAPPROPRIATEENTRYEXISTING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentCombatComboChain.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
enum {
    COMBO_ID_NONE = -999,           // the name is descriptive
    COMBO_STAGE_FINISHER = -888     // the name is descriptive
};
class CIsCombatAnimAppropriateFollowingCombo {
public:
    bool operator()(const CAnimationEntry& entry) const
    {
        const CAnimComponentCombatComboChain* combo;
        entry.GetComponent(&combo);
        if (combo->ComboID == COMBO_ID_NONE || combo->ComboID != CombatAnimCombo->ComboID)
            return false;
        if (combo->ComboStage == CombatAnimCombo->ComboStage + 1)
            return true;
        if (CurrentChainPos <= MaxComboStage && combo->ComboStage == COMBO_STAGE_FINISHER)
            return true;
        return false;
    }
private:
    const CAnimComponentCombatComboChain* CombatAnimCombo;   // +0x00
    long CurrentChainPos;                                    // +0x04
    long MaxComboStage;                                      // +0x08
};
template bool CAnimationSet::IsAppropriateEntryExisting(const CIsCombatAnimAppropriateFollowingCombo&) const;
