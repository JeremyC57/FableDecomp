// CCombatSequenceBase::IsInterruptable -- the base implementation in slot 5 of vtable 0x01278FEC
// Leaf: ?IsInterruptable@CCombatSequenceBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F06E0: vslot 4 (+0x10) GetCombatSequenceInterruptionType, then `neg ; sbb ; neg`.
// Name: Ego_r.pdb + FableWin.pdb ?IsInterruptable@CCombatSequenceBase@@UBE_NXZ (public virtual const); retail vftable 0x01278FEC (RTTI .?AVCCombatSequenceBase@@) slot 5.
// Port (agent BEH45, 2026-12-07, run uLC): was the free __fastcall stand-in ?CCombatSequenceBase_IsInterruptable@@YI_NPAUCCombatSequenceBase006f06e0@@PAX@Z over a row-local model; now the
//   member on the shared engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS: the retail slot list), so the vtable the
//   ported destructor 0x008B0A60 / ??_G 0x008B3430 emit binds this slot. Enum constants as the landed CCombatSequence_* overrides spell them
//   (no enumerator names in any PDB name set).
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#include "stlport/fable_containers.h"
#include "engine/CCombatSequenceBase.h"

bool CCombatSequenceBase::IsInterruptable() const
{
    return GetCombatSequenceInterruptionType() != 0;
}
