// operator==(const SRegionLookupKey& a, const SRegionLookupKey& b) -- region lookup keys are equal when their positions are
// Leaf: ??8@YI_NABUSRegionLookupKey@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C466B0, 5 bytes (`jmp operator==(const C2DVector&, const C2DVector&)`, 0x00C46DC0), `__fastcall`.
// Key layout: landed operator< 0x00C466C0 and constructor 0x00C46550. Callers: the list comparators 0x00C46C40 / 0x00C46C80. Descriptive (libpk, no PDB).
#include "libpk/SRegionLookupKey.h"

bool __fastcall operator==(const SRegionLookupKey& a, const SRegionLookupKey& b)
{
    return a.Position == b.Position;
}
