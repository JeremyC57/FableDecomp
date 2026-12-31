// CCombatSequenceDef::Transfer(CPersistContext& context) -- persist the def's fields one by one (ValidCombatZones, Type, InterruptionType, IsValidType, OnStartType, OnStopType, ActionList, SecondsToPredictTargetPosition, PreferIfValid)
// Leaf: ?Transfer@CCombatSequenceDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046C6F0, 112 bytes (size-optimised def TU, odd entry), thiscall, `ret 4`.
// Identity: CCombatSequenceDef::Transfer(CPersistContext&) -- proven; evidence: the catalogue row is this virtual (manifest
//   ?Transfer@CCombatSequenceDef@@UAEXAAVCPersistContext@@@Z, Ego_r.pdb name set); the nine transferred offsets and their callee
//   overloads match Ego_r.pdb CCombatSequenceDef's members and types exactly (retail offset = Ego_r offset - 4 up to ActionList, - 8 after it: STLport vectors are 12 bytes). Family G057 (seven def Transfers of nine fields).
// Callees: CPersistContext::Transfer(unsigned long&) 0x00431020, Transfer(long&) 0x00431102, Transfer(float&) 0x00431061,
//   Transfer(bool&) 0x0043314A (each bound under that name by landed defs); member-template instances Transfer<ECombatSequenceType> 0x0046C760, Transfer<ECombatSequenceInterruptionType> 0x0046C804, Transfer<ECombatSequenceIsValidType> 0x0046C8A8, Transfer<ECombatSequenceOnStartModuleType> 0x0046C94C, Transfer<ECombatSequenceOnStopModuleType> 0x0046C9F0, Transfer<vector<EActionRegisteredType>> 0x0046CA94.
// Model (HP15, RHP13-1): CCombatSequenceDef from engine/CCombatSequenceDef.h's retail branch (FABLE_RETAIL_CCOMBATSEQUENCEDEF
//   over FABLE_RETAIL_DEF_CLASS_BASE: the Ego_r members at retail offsets, the five enums forward-declared there, EActionRegisteredType
//   from engine/EActionRegisteredType.h, ActionList the shared STLport std::vector); CPersistContext stays a row-local model (its
//   member template Transfer<T>(T&) binds the instances above).
// Shape: context in edi and this in esi for the whole body; the last field's address is `add esi, N` in place.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"
class CPersistContext {
public:
    template <class T> void Transfer(T& value);            // enum instances in this TU
    template <class T> void TransferVector(std::vector<T>& value);   // 0x0046CA94 for EActionRegisteredType
};
void CCombatSequenceDef::Transfer(CPersistContext& context)
{
    context.Transfer(ValidCombatZones);
    context.Transfer(Type);
    context.Transfer(InterruptionType);
    context.Transfer(IsValidType);
    context.Transfer(OnStartType);
    context.Transfer(OnStopType);
    context.TransferVector(ActionList);
    context.Transfer(SecondsToPredictTargetPosition);
    context.Transfer(PreferIfValid);
}