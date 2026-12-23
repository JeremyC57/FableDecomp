// bool CCombatAbilityData::GetDataType<CCombatAbilityBlockingData>(CCombatAbilityBlockingData** result) -- checked cast to the blocking data
// Leaf: ??$GetDataType@VCCombatAbilityBlockingData@@@CCombatAbilityData@@QAE_NPAPAVCCombatAbilityBlockingData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737160, 31 bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare is slot 3 (`call [eax+0Ch]`) == 1; slot 3 of CCombatAbilityData is GetCombatAbilityDataType and 1 is
//   COMBAT_ABILITY_DATA_BLOCK. FableWin.pdb and Ego_d.pdb have this one instance of GetDataType, in tc_combat.obj; retail's neighbours are tc_combat.obj's
//   functions (0x00737370, 0x007374F0). Was CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedPoint>, whose getter is slot 28.
// Bytes: eax already holds 1 on the taken branch, so VC7.1 writes the `true` result as `mov al,al`.
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_MUTABLE_ITERATOR_OWNER_PASS30
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCombatAbilityBlockingData.h"

template bool CCombatAbilityData::GetDataType<CCombatAbilityBlockingData>(CCombatAbilityBlockingData** result);
