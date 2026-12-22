// CCombatAbilityStrafingData::GetCombatAbilityDataType() const -- returns 3 (COMBAT_ABILITY_DATA_STRAFE)
// Leaf: ?GetCombatAbilityDataType@CCombatAbilityStrafingData@@UBE?AW4ECombatAbilityDataType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C4CA.
// Identity: slot 3 of vftable 0x012324AC, RTTI .?AVCCombatAbilityStrafingData@@.
// Name: the spelling is in FableWin.pdb. Was the stand-in ?CCombatAbilityStrafingData_GetCombatAbilityDataType@@YIHXZ (GEN5, 2026-12-22, kit GEN_GDEL_1).
// Model: the function is the shared header's inline member; the file-local helper makes VC7.1 emit the class's vftable and with it this row's leaf. The helper is never called.
//   The whole unit is size-optimized, as the row is in retail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#pragma optimize("s", on)
#include "engine/CCombatAbilityStrafingData.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CCombatAbilityStrafingData& other)
{
    return new CCombatAbilityStrafingData(other);
}
}
