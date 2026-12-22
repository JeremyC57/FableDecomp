// CCombatAbilityMeleeAttackData::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044FC80, 29 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x01232498, RTTI .?AVCCombatAbilityMeleeAttackData@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb.
//   RTTI bases: .?AVCCombatAbilityData@@.
// Shape: only CCombatAbilityData has a destructor body (inline, empty), so the one vftable store left is the root's, 0x01232484; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCCombatAbilityData@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes.
//   The copy constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so); its home 0x00737370 is speed-optimized, so the size setting covers the class definitions
//   only. VC7.1 compiles the deleting destructor under the setting where the class is defined, and retail has 29 size-optimized bytes here.
//   The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; it is never called.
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
