// CCountedPointer<NInventory::CPerItemData>::ShareData(T* data, CCPPointerInfo* info) -- take a share of another pointer's count block: release the current one (out of line), store Data / Info, count the new block
// Leaf: ?ShareData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXPAVCPerItemData@NInventory@@PAVCCPPointerInfo@@@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C04EB, 38 bytes, `ret 8`. Callee: this instantiation's ReleaseData 0x005C04BF (out of line in this
//   size-optimised TU: the _DECL_ONLY opt-in of the shared header).
// Names (CX1, link-first group 1): FableWin.pdb ?ShareData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXPAVCPerItemData@NInventory@@PAVCCPPointerInfo@@@Z
//   (one PDB); see the kit NOTES for the class proof.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NInventory { class CPerItemData; }
template void CCountedPointer<NInventory::CPerItemData>::ShareData(NInventory::CPerItemData*, CCPPointerInfo*);
