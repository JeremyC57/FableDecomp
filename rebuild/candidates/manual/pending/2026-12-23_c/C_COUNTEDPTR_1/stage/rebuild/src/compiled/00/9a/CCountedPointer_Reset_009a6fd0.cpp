// CCountedPointer::Reset(T* data) -- (CCountedPointer<CDisplayManager>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDisplayManager@@@@QAEXPAVCDisplayManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A6FD0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x009A6BA0.
// Names (agentNF27, 2026-11-12, FAM10 NAME_FIXES; was CCountedPointer_009a6ba0::Reset, a stand-in with a local count-block model): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCDisplayManager@@@@QAEXPAVCDisplayManager@@@Z; the body stores CCountedPointer<CDisplayManager>::DeleteData 0x009A6BA0 (FAM10, row MATCH) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset: ReleaseData expanded (its trailing Data store is dead), Data = data, then the count block
//   for a non-null data re-reads Data through `this`; a failed new leaves Info 0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CDisplayManager 0x009A6BA0): only declared here
#include "engine/CCountedPointer.h"
class CDisplayManager;
template void CCountedPointer<CDisplayManager>::Reset(CDisplayManager*);
