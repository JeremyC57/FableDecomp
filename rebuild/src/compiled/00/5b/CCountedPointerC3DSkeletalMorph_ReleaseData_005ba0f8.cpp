// CCountedPointer<C3DSkeletalMorph>::ReleaseData() -- release the counted pointer: drop the shared block's RefCount and, at zero,
//   run its DeleteFunc on the block's Data and free the block; then clear Data and Info (Data first).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA0F8, 44 bytes, /Os: a COMDAT of the CTCInventoryClothing object (0x005B9641's TU).
// Identity (advisor kit r20, 2026-12-15): this 44-byte body is ReleaseData and the destructor is the 5-byte `jmp 0x005BA0F8` at
//   0x005BA4F1 (row 0x005BA4F1), the shape engine/CCountedPointer.h documents for FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA:
//   - 0x007874C0 (CTCSkeletalMorph's scalar deleting destructor) destroys its member PSkeletalMorph (Ego_r: a plain
//     CCountedPointer<C3DSkeletalMorph>) by `call 0x005BA4F1` at 0x007874CC: member destruction calls the destructor, so the
//     5-byte forwarder 0x005BA4F1 is the destructor and its jump target is this ReleaseData body;
//   - the three precedent pairs bind the same way (CComponent 0x004291DE / 0x00429C53, CAction 0x00429160 / 0x00429B72,
//     CMeshDataBank 0x0042918C / 0x00429BF9: 44-byte ReleaseData, 5-byte jmp destructor);
//   - mutable v const: 0x005B9641 calls 0x005BA0F8 at 0x005B9909 on GetPSkeletalMorph's CCountedPointer<C3DSkeletalMorph> result,
//     and 0x005BA0CC at 0x005B9901 on the const temporary of the converting constructor 0x005BA124.
//   Name: FableWin.pdb ?ReleaseData@?$CCountedPointer@VC3DSkeletalMorph@@@@QAEXXZ (one PDB set; Ego_r keeps no copy).
//   The 2026-12-14 naming pass had spelt this body as the destructor; that respell is undone here.
// Leaf: ?ReleaseData@?$CCountedPointer@VC3DSkeletalMorph@@@@QAEXXZ
// Flags: /O2 /Oy /Gr /Os
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template void CCountedPointer<C3DSkeletalMorph>::ReleaseData();
