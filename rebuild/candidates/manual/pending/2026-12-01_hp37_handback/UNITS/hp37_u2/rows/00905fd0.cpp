// CCountedPointer<CCombatActionBase>::Reset(CCombatActionBase*) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00905FD0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x0085A5A0
//   (?DeleteData@?$CCountedPointer@VCCombatActionBase@@@@SIXPAX@Z, FableWin.pdb; landed sibling binder 0x0085A840).
// Name: FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x02B3F900; one PDB). Callers: the
//   CCombatSequence OnCreate rows (CCombatAction::CreatureAction.Reset(new action)); nine landed OnCreate objects already emit a pick-any copy
//   of this spelling from engine/CCountedPointer.h's default Reset, each EQ here (HP36 census, pk --addrs).
// HP36 (RHP34-3 unit 00905fd0): was the stand-in CCountedPointer_0085a5a0::Reset(void*) (?Reset@CCountedPointer_0085a5a0@@QAEXPAX@Z, a row-local
//   count-block model). Now the shared engine/CCountedPointer.h Reset, explicitly instantiated (the landed 0x00834E40 form): the object defines
//   the same pick-any COMDAT the nine emitters do. T is only declared here, so DeleteData stays declaration only (its address is stored).
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (the owner 0x0085A640's form) so the ReleaseData copy this object also emits is 0x0085A640's body.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CCombatActionBase;
template void CCountedPointer<CCombatActionBase>::Reset(CCombatActionBase*);
