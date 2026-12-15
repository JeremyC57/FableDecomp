// CCountedPointer<const C3DSkeletalMorph>::ReleaseData() -- release the counted pointer: drop the shared block's RefCount and, at zero,
//   run its DeleteFunc on the block's Data and free the block; then clear Data and Info (Data first).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA0CC, 44 bytes, /Os: a COMDAT of the CTCInventoryClothing object (0x005B9641's TU).
// Identity (advisor kit r20, 2026-12-15): this 44-byte body is ReleaseData and the destructor is the 5-byte `jmp 0x005BA0CC` at
//   0x005BA4E5 (row 0x005BA4E5), the shape engine/CCountedPointer.h documents for FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA:
//   - 0x007874C0 (CTCSkeletalMorph's scalar deleting destructor) destroys its member PSkeletalMorph (Ego_r: a plain
//     CCountedPointer<C3DSkeletalMorph> at +0x20 in the PDB layout, +0x1C in retail) by `call 0x005BA4F1`: member destruction
//     calls the destructor, so the 5-byte forwarders 0x005BA4F1 / 0x005BA4E5 are the destructors and their jump targets
//     0x005BA0F8 / 0x005BA0CC the ReleaseData bodies;
//   - the three precedent pairs bind the same way (CComponent 0x004291DE / 0x00429C53, CAction 0x00429160 / 0x00429B72,
//     CMeshDataBank 0x0042918C / 0x00429BF9: 44-byte ReleaseData, 5-byte jmp destructor);
//   - const v mutable: 0x005B9641 calls 0x005BA0CC at 0x005B9901 on the temporary built by the converting constructor 0x005BA124
//     (a CCountedPointer<const C3DSkeletalMorph>), and 0x005BA0F8 at 0x005B9909 on GetPSkeletalMorph's mutable result.
//   Name: FableWin.pdb ?ReleaseData@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAEXXZ (one PDB set; Ego_r keeps no copy).
//   The 2026-12-14 naming pass had spelt this body as the destructor; that respell is undone here.
// Leaf: ?ReleaseData@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAEXXZ
// Flags: /O2 /Oy /Gr /Os
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template void CCountedPointer<const C3DSkeletalMorph>::ReleaseData();
