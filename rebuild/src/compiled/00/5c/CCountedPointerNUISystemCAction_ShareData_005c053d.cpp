// CCountedPointer<std::vector<NInventory::CItem>>::ShareData(std::vector<NInventory::CItem>* data, CCPPointerInfo* info) -- adopt another pointer's share: when the info differs, release the current one (ReleaseData, called), take data and info, add a reference
// Leaf: ?ShareData@?$CCountedPointer@V?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@@QAEXPAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@PAVCCPPointerInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C053D, 38 bytes, thiscall `ret 8`; a size-optimised COMDAT that calls ReleaseData 0x005C0511.
// Name (LF11 link-first, 2026-12-20): FableWin.pdb 0x02371227 ?ShareData@?$CCountedPointer@V?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@@QAEXPAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@PAVCCPPointerInfo@@@Z (one PDB set); the retail callers bind 0x005C053D under it (census).
//   Was the shared stand-in ?ShareData@CCPtr@@QAEXPAXPAJ@Z, which four rows defined (0x0042943A, 0x00578C2A, 0x005C053D, 0x005C058F), with its release
//   helper bound under the placeholder ?ReleaseCur_005c0511@CCPtr@@QAEXXZ.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h ShareData (the header body), pick-any like every other instance;
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY keeps ReleaseData (its own row 0x005C0511) a call, as retail.
// Inline-budget: `#pragma optimize("s", on)` kept from HEAD (retail's size body: ReleaseData called, not expanded).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "stlport/fable_containers.h"
namespace NInventory { class CItem; }
#include "engine/CCountedPointer.h"

template void CCountedPointer<std::vector<NInventory::CItem> >::ShareData(std::vector<NInventory::CItem>* data, CCPPointerInfo* info);
