// CCombatSequenceGeneric::IsSequenceWithActions() const -- true when the def's ActionList holds any non-zero registered action type; vftable 0x01261D74 slot 14
// Leaf: ?IsSequenceWithActions@CCombatSequenceGeneric@@UBE_NXZ
// HP13 (2026-11-29, RHP12-2): moved from a flat stand-in onto engine/CCombatSequenceGeneric.h (FABLE_RETAIL_CCOMBATSEQUENCEGENERIC + the HP11
//   _VIRTUALS override list, vftable 0x01261D74), its base engine/CCombatSequenceBase.h and the new engine/CCombatSequenceDef.h (Ego_r.pdb
//   layout at retail offsets; Def is the CDefPointer<const CCombatSequenceDef> at +0x28). Self from Ego_r.pdb + FableWin.pdb.
//   The base comes from the header (its CombatActions vector is not read); the def's ActionList is the STLport vector at +0x54 (Ego_r +0x58).
//   The loop keeps `last` in a register since nothing in it stores to memory; an early `return true` gives the two bool tails.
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

bool CCombatSequenceGeneric::IsSequenceWithActions() const
{
    const CCombatSequenceDef* def = Def.operator->();
    for (std::vector<EActionRegisteredType>::const_iterator action = def->ActionList.begin(); action != def->ActionList.end(); ++action) {
        if (*action != 0)
            return true;
    }
    return false;
}
