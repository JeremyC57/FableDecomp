// CCountedPointer<C3DAnimationSequence>::Reset(C3DAnimationSequence* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VC3DAnimationSequence@@@@QAEXPAVC3DAnimationSequence@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A52CE0, oracle length 103 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x0322CDB0 (one PDB set) ?Reset@?$CCountedPointer@VC3DAnimationSequence@@@@QAEXPAVC3DAnimationSequence@@@Z; the retail
//   callers bind 0x00A52CE0 under it (link probe wrong binding: they bound the pick-any copy in 0x00A4FE60). Was a local count-block stand-in class view.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00695A00 / 0x00618660. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData
//   (0x00A51190, this kit) an external; T is only declared.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class C3DAnimationSequence;
template void CCountedPointer<C3DAnimationSequence>::Reset(C3DAnimationSequence* data);
