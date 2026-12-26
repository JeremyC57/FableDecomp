// CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing(const CCombatTypeDef&, long) const -- is the indexed ring at or beyond the def's outer-ring start index
// Leaf: ?IsCombatRingOuterRing@CCombatWheel@CDefendingCombatantInfo@@QBE_NABVCCombatTypeDef@@J@Z   (Ego_r.pdb, FableWin.pdb)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E84A0, length 60 bytes (+ int3 padding). No callees.
// The ring vector holds 28-byte rings (size() is the signed /28 reciprocal multiply); an index past the
// end is false, otherwise `ring.Index >= def->DefenderWheelOuterRingStartIndex` (PDB +0x50, read at
// +0x48 in retail: two containers before it are 4 bytes smaller) with the ternary giving the bare `setge`.
// Retail std::vector is {first, last, end_of_storage} (12 bytes, no allocator slot; the Ego_r
// PDB layouts carry a 16-byte vector, so every member after one sits 4 bytes lower in retail).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
#include "stlport/fable_map.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CDefendingCombatantInfo.h"

bool CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing(const CCombatTypeDef& def, long ring) const
{
    if ((unsigned long)ring < CombatRings.size())
        return CombatRings[ring].Index >= def.DefenderWheelOuterRingStartIndex ? true : false;
    return false;
}
