// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<NInventory::CPerItemData>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's out-of-line scalar deleting destructor
// Leaf: ?DeleteData@?$CCountedPointer@VCPerItemData@NInventory@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C18E3, 12 bytes: `test ecx,ecx ; je ; push 1 ; call 0x005C1537 ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x005C1946 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in tc_inventory_base.obj; also its public name), FableWin.pdb (tc_inventory_base.obj); not among the carved Ego_d.pdb records: ?DeleteData@?$CCountedPointer@VCPerItemData@NInventory@@@@SIXPAX@Z.
// CPerItemData has no virtual destructor: retail calls its scalar deleting destructor 0x005C1537 directly (FableWin.pdb
//   ??_GCPerItemData@NInventory@@QAEPAXI@Z; landed row 0x005C1537).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#include "fable_compiler.h"
#include "engine/CTCInventoryItem.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s",on)
// (size-optimised module, as the landed ??_G 0x005C1537: /Os keeps the scalar deleting destructor out of line; the pragma follows the
//  includes because the STLport headers end their size blocks with `#pragma optimize("", on)`)

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NInventory::CPerItemData>::DeleteData(void*);