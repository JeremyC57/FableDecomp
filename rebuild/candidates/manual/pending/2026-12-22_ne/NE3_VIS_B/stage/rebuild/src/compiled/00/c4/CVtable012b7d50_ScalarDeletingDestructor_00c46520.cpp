// CRegionVisitor::`scalar deleting destructor'(unsigned int) -- the inline empty destructor expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCRegionVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C46520, 31 bytes, thiscall `ret 4`.
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CRegionVisitor::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity: slot 1 of the vtable 0x012B7D50 (slot 0 _purecall), the abstract base of the region visitors: CRegionSnapshot's constructor 0x00C46400 stores the table
//   0x012B7D58 of the derived CRegionCopier, whose destructor 0x00C464F0 puts this one back. The landed CRegionMap::ForEach 0x00C465B0 takes the class under this name.
//   libpk has no PDB or RTTI; the class name is descriptive (was the stand-in CVtable_012b7d50).
#include "libpk/CRegionVisitors.h"

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CRegionCopier& other)
{
    return new CRegionCopier(other);
}
}
