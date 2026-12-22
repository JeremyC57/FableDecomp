// CCombatAbilityData::GetCombatAbilityDataType() const -- returns 0 (COMBAT_ABILITY_DATA_NULL)
// Leaf: ?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C45B.
// Identity: slot 3 of vftable 0x01232484, RTTI .?AVCCombatAbilityData@@.
// Name: the spelling is in FableWin.pdb. Was the stand-in ?CCombatAbilityData_GetCombatAbilityDataType@@YI?AW4ECombatAbilityDataType@@PAVCCombatAbilityData@@@Z (GEN5, 2026-12-22, kit GEN_GDEL_1).
// Model: the function is the shared header's inline member; the file-local helper makes VC7.1 emit the class's vftable and with it this row's leaf. The helper is never called.
//   The whole unit is size-optimized, as the row is in retail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#pragma optimize("s", on)
#include "engine/CCombatAbilityData.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CCombatAbilityData& other)
{
    return new CCombatAbilityData(other);
}
}
