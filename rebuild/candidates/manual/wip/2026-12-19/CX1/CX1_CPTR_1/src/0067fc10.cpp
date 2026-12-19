// CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067FC10, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x0067F650.
// Names (CX1, link-first group 2; was CCountedPointer_0067f650::Reset, a stand-in with a local count-block model): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@@Z (one PDB); the body stores
//   CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::DeleteData 0x0067F650 (landed under that PDB spelling, NF282) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset: ReleaseData expanded (its trailing Data store is dead), Data = data, then the count block
//   for a non-null data re-reads Data through `this`; a failed new leaves Info 0. DeleteData is only declared (_DECL_ONLY: T is incomplete here; its body is the row 0x0067F650).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NHitLocations { class CPhysicalPrimitiveBase; }
template void CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset(NHitLocations::CPhysicalPrimitiveBase*);
