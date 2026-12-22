// CCombatAbilityMeleeAttackData::GetCombatAbilityDataType() const -- returns 2 (COMBAT_ABILITY_DATA_MELEE_ATTACK)
// Leaf: ?GetCombatAbilityDataType@CCombatAbilityMeleeAttackData@@UBE?AW4ECombatAbilityDataType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C4A0.
// Identity: slot 3 of vftable 0x01232498, RTTI .?AVCCombatAbilityMeleeAttackData@@.
// Name: the spelling is in FableWin.pdb. Was the stand-in ?CCombatAbilityMeleeAttackData_GetCombatAbilityDataType@@YIHXZ (GEN5, 2026-12-22, kit GEN_GDEL_1).
// Model: the function is the shared header's inline member; the file-local helper makes VC7.1 emit the class's vftable and with it this row's leaf. The helper is never called.
//   The copy constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so); its home 0x00737370 is speed-optimized, so the size setting covers the class definitions
//   only. VC7.1 compiles this function under the setting where the class is defined, and retail has 4 size-optimized bytes here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA_IMPLICIT_COPY
#pragma optimize("s", on)
#include "engine/CCombatAbilityMeleeAttackData.h"
#pragma optimize("", on)

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CCombatAbilityMeleeAttackData& other)
{
    return new CCombatAbilityMeleeAttackData(other);
}
}
