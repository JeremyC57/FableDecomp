// CCountedPointer<const C3DSkeletalMorph>::~CCountedPointer() -- `{ ReleaseData(); }`, compiled as the tail jump `jmp 0x005BA0CC`.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA4E5, 5 bytes (e9 e2 fb ff ff), a COMDAT of the CTCInventoryClothing object (/Os). It sat
//   in the manifest gap after 0x005BA48A (manifest-gaps.tsv: 12 bytes, this jump then the 7-byte body at 0x005BA4EA).
// Identity (advisor kit r20, 2026-12-15): the const twin of the destructor 0x005BA4F1 (`jmp 0x005BA0F8`); its target 0x005BA0CC is
//   ReleaseData<const C3DSkeletalMorph>, the body 0x005B9641 calls at 0x005B9901 on its const temporary. Retail has no direct
//   caller (the clothing object's copy kept by the linker; 0x005B9641 expands the destructor to the ReleaseData call).
//   FableWin.pdb ??1?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@XZ (one PDB set).
// Body: the header's FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA destructor, as 0x005BA4F1 and the landed 0x00429C53.
// Leaf: ??1?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@XZ
// Flags: /O2 /Oy /Gr /Os
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template CCountedPointer<const C3DSkeletalMorph>::~CCountedPointer();
