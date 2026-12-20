// CCountedPointer<CBankFileAsyncData>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCBankFileAsyncData@@@@QAEXPAVCBankFileAsyncData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A4490, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x009A42B0 as the count block's DeleteFunc.
// Names (CX1, link-first binder of 0x009A42B0; was a stand-in with a local count-block model): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCBankFileAsyncData@@@@QAEXPAVCBankFileAsyncData@@@Z (one PDB); the body stores CCountedPointer<CBankFileAsyncData>::DeleteData 0x009A42B0 (same kit).
// Shape: engine/CCountedPointer.h Reset, the form of the landed 0x0067FC10 / 0x007323D0: ReleaseData expanded (its trailing Data store is dead),
//   Data = data, then the count block for a non-null data re-reads Data through `this`; a failed new leaves Info 0. DeleteData is only declared
//   (_DECL_ONLY: T is incomplete here; its body is the row 0x009A42B0).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CBankFileAsyncData;
template void CCountedPointer<CBankFileAsyncData>::Reset(CBankFileAsyncData*);
