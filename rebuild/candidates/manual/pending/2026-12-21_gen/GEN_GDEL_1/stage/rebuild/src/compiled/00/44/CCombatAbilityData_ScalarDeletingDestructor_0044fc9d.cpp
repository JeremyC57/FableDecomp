// CCombatAbilityStrafingData::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCCombatAbilityStrafingData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044FC9D, 29 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012324AC, RTTI .?AVCCombatAbilityStrafingData@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCCombatAbilityData@@.
// Shape: only CCombatAbilityData has a destructor body (inline, empty), so the one vftable store left is the root's, 0x01232484; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCCombatAbilityData@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The derived destructor is implicit: both PDBs flag it compiler-generated. The whole unit is size-optimized, as retail's 29 bytes here are.
//   The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; it is never called.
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
