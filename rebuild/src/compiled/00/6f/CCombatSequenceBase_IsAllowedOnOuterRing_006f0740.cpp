// CCombatSequenceBase::IsAllowedOnOuterRing -- the base implementation in slot 11 of vtable 0x01278FEC
// Leaf: ?IsAllowedOnOuterRing@CCombatSequenceBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F0740: vslot 15 (+0x3C) GetZone, bit 7 (COMBAT_ZONE_OUTER_RING) as `shr eax,7 ; and eax,1`.
// Name: Ego_r.pdb + FableWin.pdb ?IsAllowedOnOuterRing@CCombatSequenceBase@@UBE_NXZ (public virtual const); retail vftable 0x01278FEC (RTTI .?AVCCombatSequenceBase@@) slot 11.
// Port (agent BEH45, 2026-12-07, run uLC): was the free __fastcall stand-in ?CCombatSequenceBase_IsAllowedOnOuterRing@@YIIPAVCCombatSequenceBase@@PAX@Z over a row-local model; now the
//   member on the shared engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS: the retail slot list), so the vtable the
//   ported destructor 0x008B0A60 / ??_G 0x008B3430 emit binds this slot. Enum constants as the landed CCombatSequence_* overrides spell them
//   (no enumerator names in any PDB name set).
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_COMBAT_DEFENDER_ZONE_PASS23
#include "stlport/fable_containers.h"
#include "engine/ECombatZone.h"
#include "engine/CCombatSequenceBase.h"

bool CCombatSequenceBase::IsAllowedOnOuterRing() const
{
    return (GetZone() & COMBAT_ZONE_OUTER_RING) != 0;
}
