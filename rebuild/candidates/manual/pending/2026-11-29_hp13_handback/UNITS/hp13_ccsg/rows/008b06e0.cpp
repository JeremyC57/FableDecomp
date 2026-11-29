// CCombatSequenceGeneric::GetFramesToPredictTargetPosition() const -- the def's SecondsToPredictTargetPosition (+0x60) times the constant frame rate, truncated (CRT _ftol tail jump); vftable 0x01261D74 slot 16
// Leaf: ?GetFramesToPredictTargetPosition@CCombatSequenceGeneric@@MBEJXZ
// HP13 (2026-11-29, RHP12-2): moved from a flat stand-in onto engine/CCombatSequenceGeneric.h (FABLE_RETAIL_CCOMBATSEQUENCEGENERIC + the HP11
//   _VIRTUALS override list, vftable 0x01261D74), its base engine/CCombatSequenceBase.h and the new engine/CCombatSequenceDef.h (Ego_r.pdb
//   layout at retail offsets; Def is the CDefPointer<const CCombatSequenceDef> at +0x28). Self from Ego_r.pdb + FableWin.pdb.
//   CMainGameComponent::GetConstantFPS (Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ, inline) reads the protected static
//   ConstantFPS 0x01375550 (?ConstantFPS@CMainGameComponent@@1JA) through engine/CMainGameComponent.h.
#include "engine/CMainGameComponent.h"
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

long CCombatSequenceGeneric::GetFramesToPredictTargetPosition() const
{
    return (long)(CMainGameComponent::GetConstantFPS() * Def->SecondsToPredictTargetPosition);
}
