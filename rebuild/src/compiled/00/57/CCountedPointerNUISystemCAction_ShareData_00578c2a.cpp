// CCountedPointer<NUISystem::CComponentContainer>::ShareData(NUISystem::CComponentContainer* data, CCPPointerInfo* info) -- adopt another pointer's share: when the info differs, release the current one (ReleaseData, called), take data and info, add a reference
// Leaf: ?ShareData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXPAVCComponentContainer@NUISystem@@PAVCCPPointerInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00578C2A, 38 bytes, thiscall `ret 8`; a size-optimised COMDAT that calls ReleaseData 0x00578A8D.
// Name (LF11 link-first, 2026-12-20): FableWin.pdb 0x023D1537 ?ShareData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXPAVCComponentContainer@NUISystem@@PAVCCPPointerInfo@@@Z (one PDB set); the retail callers bind 0x00578C2A under it (census).
//   Was the shared stand-in ?ShareData@CCPtr@@QAEXPAXPAJ@Z, which four rows defined (0x0042943A, 0x00578C2A, 0x005C053D, 0x005C058F), with its release
//   helper bound under the placeholder ?ReleaseCur_00578a8d@CCPtr@@QAEXXZ.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h ShareData (the header body), pick-any like every other instance;
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY keeps ReleaseData (its own row 0x00578A8D) a call, as retail.
// Inline-budget: `#pragma optimize("s", on)` kept from HEAD (retail's size body: ReleaseData called, not expanded).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
namespace NUISystem { class CComponentContainer; }
#include "engine/CCountedPointer.h"

template void CCountedPointer<NUISystem::CComponentContainer >::ShareData(NUISystem::CComponentContainer* data, CCPPointerInfo* info);
