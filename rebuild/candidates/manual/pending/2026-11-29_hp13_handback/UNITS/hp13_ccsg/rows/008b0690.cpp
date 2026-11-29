// CCombatSequenceGeneric::IsToPreferSequenceWhenValid() const -- the def's PreferIfValid (+0x64) when it names an IsValid module (IsValidType +0x48), else false; vftable 0x01261D74 slot 13
// Leaf: ?IsToPreferSequenceWhenValid@CCombatSequenceGeneric@@UBE_NXZ
// HP13 (2026-11-29, RHP12-2): moved from a flat stand-in onto engine/CCombatSequenceGeneric.h (FABLE_RETAIL_CCOMBATSEQUENCEGENERIC + the HP11
//   _VIRTUALS override list, vftable 0x01261D74), its base engine/CCombatSequenceBase.h and the new engine/CCombatSequenceDef.h (Ego_r.pdb
//   layout at retail offsets; Def is the CDefPointer<const CCombatSequenceDef> at +0x28). Self from Ego_r.pdb + FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26    // operator-> returns Object directly (FableWin.pdb ??C body): no Get copy
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_VIRTUALS
#include "stlport/fable_map.h"                              // std::map for the OnCreateSpecial slot (_VIRTUALS)
#include "engine/CDefPointer.h"
#include "engine/CCombatSequenceDef.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CCombatSequenceGeneric.h"

bool CCombatSequenceGeneric::IsToPreferSequenceWhenValid() const
{
    const CCombatSequenceDef* def = Def.operator->();
    if (def->IsValidType)
        return def->PreferIfValid;
    return false;
}
