// CCountedPointer<C3DSkeletalMorph>::~CCountedPointer() -- `{ ReleaseData(); }`, compiled as the tail jump `jmp 0x005BA0F8`.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA4F1, 5 bytes (e9 02 fc ff ff), a COMDAT of the CTCInventoryClothing object (/Os).
// Identity (advisor kit r20, 2026-12-15): the destructor. 0x007874C0 (CTCSkeletalMorph's scalar deleting destructor) destroys its
//   member PSkeletalMorph (Ego_r: CCountedPointer<C3DSkeletalMorph>) by `call 0x005BA4F1` at 0x007874CC; the 44-byte jump target
//   0x005BA0F8 is ReleaseData (the CComponent 0x00429C53 -> 0x004291DE pair has the same shape; Ego_r.pdb's
//   ??1?$CCountedPointer@VCComponent@NUISystem@@@@QAE@XZ is a 5-byte function). FableWin.pdb ??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ
//   (one PDB set). Was the local model `_Dest_val(Alloc*, CountedPtr*)` forwarding to `Alloc_destroy` (manifest label propagated).
// Body: the header's FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA destructor, as the landed 0x00429C53; ReleaseData stays out of line.
// Leaf: ??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ
// Flags: /O2 /Oy /Gr /Os
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template CCountedPointer<C3DSkeletalMorph>::~CCountedPointer();
