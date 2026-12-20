// CCountedPointer<C3DAnimationSequenceData>::Reset(C3DAnimationSequenceData* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VC3DAnimationSequenceData@@@@QAEXPAVC3DAnimationSequenceData@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A52D90, oracle length 103 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x0322CFB0 (one PDB set) ?Reset@?$CCountedPointer@VC3DAnimationSequenceData@@@@QAEXPAVC3DAnimationSequenceData@@@Z; the retail
//   callers bind 0x00A52D90 under it (link probe wrong binding: they bound the pick-any copy in 0x00A4FE60). Was a local count-block stand-in class view.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00695A00 / 0x00618660. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData
//   (0x00A511A0, this kit) an external; T is only declared.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class C3DAnimationSequenceData;
template void CCountedPointer<C3DAnimationSequenceData>::Reset(C3DAnimationSequenceData* data);
