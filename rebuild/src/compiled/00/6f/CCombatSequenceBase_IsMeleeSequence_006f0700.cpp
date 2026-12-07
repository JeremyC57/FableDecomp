// CCombatSequenceBase::IsMeleeSequence -- the base implementation in slot 7 of vtable 0x01278FEC
// Leaf: ?IsMeleeSequence@CCombatSequenceBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F0700: vslot 3 (+0xC) GetCombatSequenceType compared with 1.
// Name: Ego_r.pdb + FableWin.pdb ?IsMeleeSequence@CCombatSequenceBase@@UBE_NXZ (public virtual const); retail vftable 0x01278FEC (RTTI .?AVCCombatSequenceBase@@) slot 7.
// Port (agent BEH45, 2026-12-07, run uLC): was the free __fastcall stand-in ?CCombatSequenceBase_IsMeleeSequence@@YIHPAVCCombatSequenceBase@@PAX@Z over a row-local model; now the
//   member on the shared engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS: the retail slot list), so the vtable the
//   ported destructor 0x008B0A60 / ??_G 0x008B3430 emit binds this slot. Enum constants as the landed CCombatSequence_* overrides spell them
//   (no enumerator names in any PDB name set).
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#include "stlport/fable_containers.h"
#include "engine/CCombatSequenceBase.h"

bool CCombatSequenceBase::IsMeleeSequence() const
{
    return GetCombatSequenceType() == 1;
}
