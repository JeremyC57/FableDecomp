// CCountedPointer<NInventory::CPerItemData>::ReleaseData() -- release one counted pointer
// Leaf: ?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C04BF, 44 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
// The count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is freed. Data and then Info are cleared.
// Name: FableWin.pdb 0x01F922D0 (?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ). The body equals ReleaseData<CComponent> 0x004291DE instruction by
//   instruction; ShareData 0x005C04EB and Reset 0x005C1946 call it; the destructor is the 5-byte `jmp 005C04BF` at 0x005C077A (as 0x00429C53 for CComponent).
//   Was landed as ~CCountedPointer: the callers that destroy a CItem expand the destructor and call this body.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#pragma optimize("s", on)
namespace NInventory { class CPerItemData; }
template void CCountedPointer<NInventory::CPerItemData>::ReleaseData();
