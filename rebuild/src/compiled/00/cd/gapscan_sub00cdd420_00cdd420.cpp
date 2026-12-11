// CSpawnedFuncBase::OnInterrupted -- the base class's empty virtual (`ret`), vftable slot 6 of ??_7CSpawnedFuncBase@@6B@ (0x012C2F9C).
// Leaf: ?OnInterrupted@CSpawnedFuncBase@@UAEXXZ
// Identity (C32X, CSpawnedFunc slot-owner respell; was the stand-in ?Hook@T@@QAEXXZ):
//   - name: FableWin.pdb ?OnInterrupted@CSpawnedFuncBase@@UAEXXZ (ghidra_out/fablewin_pdb_names.tsv line 158512, donor 0x03B0A350; one PDB set);
//   - slot: retail 0x012C2FB4 (slot 6 of the CSpawnedFuncBase vftable stored by the ctor 0x00CDD450) holds 0x00cdd420; derived classes
//     put their landed overrides in the same slot (CQ_HangingTreeEvilScript::CHTE_AssaultGuard::OnInterrupted 0x00D6AE70 at 0x012D2254);
//   - order: FableWin donor order OnPredicateFail 0x03B0A340 < OnInterrupted 0x03B0A350 is retail's 0x00CDD410 < 0x00CDD420.
// Layout: the shared engine/CSpawnedFuncBase.h retail class (FABLE_RETAIL_SUSPENDABLE_PROCESS); its contract wants CCharString and
//   CCountedPointer<T> defined first (CCharString: the one-pointer model the header's includers use; nothing here touches it).
class CCharStringData;
class CCharString {
public:
    CCharStringData* PStringData;
    ~CCharString();                                     // 0x0099EAE0
};
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"

void CSpawnedFuncBase::OnInterrupted()
{
}
