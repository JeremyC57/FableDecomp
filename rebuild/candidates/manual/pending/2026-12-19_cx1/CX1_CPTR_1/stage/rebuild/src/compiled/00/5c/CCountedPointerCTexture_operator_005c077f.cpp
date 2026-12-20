// CCountedPointer<NInventory::CPerItemData>::operator=(const CCountedPointer& other) -- share the other pointer's data and count block, return *this
// Leaf: ??4?$CCountedPointer@VCPerItemData@NInventory@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C077F, 23 bytes, thiscall, `ret 4`; size-optimised TU. Calls ShareData 0x005C04EB out of line.
// Names (CX1, link-first binder of 0x005C04EB; was a local `CCPtr::AssignFrom` stand-in): FableWin.pdb ??4?$CCountedPointer@VCPerItemData@NInventory@@@@QAEAAV0@ABV0@@Z
//   (one PDB); the callee is CCountedPointer<NInventory::CPerItemData>::ShareData 0x005C04EB (FableWin.pdb, same kit).
// Shape: engine/CCountedPointer.h operator= (ShareData(other.Data, other.Info); return *this), ShareData declared only (_SHAREDATA_DECL_ONLY).
#pragma optimize("s",on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NInventory { class CPerItemData; }
template CCountedPointer<NInventory::CPerItemData>& CCountedPointer<NInventory::CPerItemData>::operator=(const CCountedPointer<NInventory::CPerItemData>&);
