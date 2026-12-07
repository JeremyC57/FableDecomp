// CCombatSequence_WillForcePushLongRange::IsInterruptableDueToZoneChange() const -- slot override: returns false
// Leaf: ?IsInterruptableDueToZoneChange@CCombatSequence_WillForcePushLongRange@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B5390. Identity: slot 6 of vftable 0x0127A30C (RTTI .?AVCCombatSequence_WillForcePushLongRange@@ : CCombatSequenceBase);
//   FableWin.pdb only (one PDB, used as proven; 0x02A378A0) ?IsInterruptableDueToZoneChange@CCombatSequence_WillForcePushLongRange@@UBE_NXZ.
// Port + respell (agent BEH49, 2026-12-07, run uFP): was the made-up free __fastcall ?CCombatSequence_WillForcePushLongRange_IsInterruptableDueToZoneChange@@YI_NXZ; now the member on
//   engine/CCombatSequence_WillForcePushLongRange.h (new _VIRTUAL_MODEL: the full override list), the landed CCombatSequence_WillForcePush slot form
//   (0x008B52B0..0x008B5300). The ??_G row 0x008B53D0 (this run) emits the vftable whose slot 6 this is (vtgate2 with VTG_EXTRA).
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_VIRTUAL_MODEL
#include "engine/CCombatSequence_WillForcePushLongRange.h"

bool CCombatSequence_WillForcePushLongRange::IsInterruptableDueToZoneChange() const
{
    return false;
}
