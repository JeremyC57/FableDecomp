// CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::ShareData(T* data, CCPPointerInfo* info) -- take a share of another pointer's count block: release the current one (out of line), store Data / Info, count the new block
// Leaf: ?ShareData@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@PAVCCPPointerInfo@@@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461B5C, 38 bytes, `ret 8`. Callee: this instantiation's ReleaseData 0x0044F3B2 (out of line in this
//   size-optimised TU: the _DECL_ONLY opt-in of the shared header).
// Names (CX1, link-first group 1): FableWin.pdb ?ShareData@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@PAVCCPPointerInfo@@@Z
//   (one PDB); its caller 0x00461ACD already binds the row under the counted pointer of that class.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NHitLocations { class CPhysicalPrimitiveBase; }
template void CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::ShareData(NHitLocations::CPhysicalPrimitiveBase*, CCPPointerInfo*);
